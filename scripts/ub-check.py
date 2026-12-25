import os
import shutil
import subprocess
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass

mainfiles, auxfiles, examples, skiptests = eval(
    open(os.environ["files_to_test_file"]).read()
)
runs_on = os.environ.get("RUNS_ON")
vsinstall = os.environ.get("VSINSTALL")
try:
    jobs = max(1, int(os.environ.get("UB_CHECK_JOBS", "1")))
except ValueError:
    jobs = 1

RED = "\033[0;31m"
GREEN = "\033[0;32m"
YELLOW = "\033[0;33m"
BLUE = "\033[0;34m"
PURPLE = "\033[0;35m"
CYAN = "\033[0;36m"
WHITE = "\033[0;37m"
RESET = "\033[0m"

incolor = lambda color, text: f"{color}{text}{RESET}"


def load_vcvars_env():
    """
    Run vcvars64.bat once and capture the resulting environment, so MSVC
    compile commands can reuse it instead of calling vcvars64.bat every time.
    """
    if not vsinstall:
        raise RuntimeError(
            "VSINSTALL environment variable is required for Windows UB checks."
        )
    vcvars64_bat = os.path.join(vsinstall, "VC", "Auxiliary", "Build", "vcvars64.bat")
    result = subprocess.run(
        f'call "{vcvars64_bat}" && set',
        shell=True,
        capture_output=True,
    )
    stdout = result.stdout.decode(errors="replace")
    stderr = result.stderr.decode(errors="replace")
    if result.returncode != 0:
        raise RuntimeError(
            f"Failed to run {vcvars64_bat} (exit code {result.returncode}):\n"
            f"---- stdout ----\n{stdout}\n---- stderr ----\n{stderr}"
        )
    env = {}
    for line in stdout.splitlines():
        key, sep, value = line.partition("=")
        if sep and key:
            env[key] = value
    return env


# Environment for MSVC compile commands (None on non-Windows runners).
msvc_env = load_vcvars_env() if runs_on == "x86_64 Windows" else None


@dataclass(frozen=True)
class Status:
    errcode: int
    color: str

    def __str__(self):
        return f"{self.__class__.__name__}({self.errcode})"

    def colored(self):
        return f"{self.color}{self}{RESET}"


@dataclass(frozen=True)
class CompileOK(Status):
    errcode: int = 0
    color: str = GREEN


@dataclass(frozen=True)
class CE(Status):
    errcode: int
    color: str = RED


@dataclass(frozen=True)
class AC(Status):
    errcode: int = 0
    color: str = GREEN


@dataclass(frozen=True)
class RE(Status):
    errcode: int
    color: str = RED


@dataclass(frozen=True)
class WA(Status):
    errcode: int
    color: str = RED


@dataclass(frozen=True)
class Skipped(Status):
    errcode: int = 0
    color: str = BLUE


def ub_check(mainfile, auxfiles, examples, skiptest):
    """
    Check for undefined behavior.
    """

    print(incolor(BLUE, f"Test for {mainfile}..."))

    if skiptest:
        print(
            incolor(
                BLUE,
                f"Test for {mainfile} skipped because file {mainfile + '.skip_test'} exists\n",
            )
        )
        return False, {mainfile: [Skipped()]}

    def gen(
        compilers,
        standards,
        optimizations,
        auxfiles,
        sanitizers,
        mainfile,
        omit_ms_style=False,
    ):
        assert compilers is not None and compilers != []
        assert standards is not None and standards != []
        assert optimizations is not None and optimizations != []
        assert sanitizers is not None and sanitizers != []

        def arrgen():
            if not omit_ms_style:
                return [
                    f'{compiler} {standard} {optimization} {sanitizer} {" ".join(auxfiles)} -o {mainfile.split(".")[0]}{c_name}{s_name}{o_name}{san_name}'
                    for compiler, c_name in compilers
                    for standard, s_name in standards
                    for optimization, o_name in optimizations
                    for sanitizer, san_name in sanitizers
                ]
            else:
                return [
                    f'{compiler} {standard} {optimization} {sanitizer} {" ".join(auxfiles)} /Fe:{os.path.normpath(mainfile.split(".")[0])}{c_name}{s_name}{o_name}{san_name} /Fo:{os.path.normpath(mainfile.split(".")[0])}{c_name}{s_name}{o_name}{san_name}.obj{os.sep}'
                    for compiler, c_name in compilers
                    for standard, s_name in standards
                    for optimization, o_name in optimizations
                    for sanitizer, san_name in sanitizers
                ]

        def productgen():
            return [
                f'{os.path.normpath(mainfile.split(".")[0])}{c_name}{s_name}{o_name}{san_name}'
                for _, c_name in compilers
                for _, s_name in standards
                for _, o_name in optimizations
                for _, san_name in sanitizers
            ]

        return (arrgen(), productgen())

    concat = lambda a, b: (a[0] + b[0], a[1] + b[1])
    config_map = {
        "x86_64 NOI Linux": gen(
            compilers=[
                ("g++-9 -Wno-unused-result", ".GCC9"),
            ],
            standards=[
                ("-std=c++14", ".CPP14"),
            ],
            optimizations=[("-O0", ".O0"), ("-O2", ".O2"), ("-O3", ".O3")],
            sanitizers=[("", ".NA")],
            auxfiles=auxfiles,
            mainfile=mainfile,
        ),
        "x86_64 Ubuntu": concat(
            gen(
                compilers=[
                    ("clang++ -Wno-unused-result", ".Clang"),
                    ("g++ -Wno-unused-result", ".GCC"),
                ],
                standards=[
                    ("-std=c++17", ".CPP17"),
                    ("-std=c++2a", ".CPP20"),
                ],
                optimizations=[("-O0", ".O0"), ("-O2", ".O2"), ("-O3", ".O3")],
                sanitizers=[("", ".NA")],
                auxfiles=auxfiles,
                mainfile=mainfile,
            ),
            gen(
                compilers=[
                    ("clang++ -Wno-unused-result", ".Clang"),
                    ("g++ -Wno-unused-result", ".GCC"),
                ],
                standards=[
                    ("-std=c++17", ".CPP17"),
                    ("-std=c++2a", ".CPP20"),
                ],
                optimizations=[("", ".NA")],
                sanitizers=[("-fsanitize=undefined,address", ".UBSAN-ASAN")],
                auxfiles=auxfiles,
                mainfile=mainfile,
            ),
        ),
        "x86_64 Alpine": gen(
            compilers=[
                ("clang++ -Wno-unused-result", ".Clang"),
                ("g++ -Wno-unused-result", ".GCC"),
            ],
            standards=[
                ("-std=c++17", ".CPP17"),
                ("-std=c++2a", ".CPP20"),
            ],
            optimizations=[("-O0", ".O0"), ("-O2", ".O2"), ("-O3", ".O3")],
            sanitizers=[("", ".NA")],
            auxfiles=auxfiles,
            mainfile=mainfile,
        ),
        "x86_64 Windows": concat(
            gen(
                compilers=[
                    (
                        "clang++ -Wno-unused-result -D_CRT_SECURE_NO_WARNINGS -Wl,/STACK:8388608",
                        ".Clang",
                    ),
                    (
                        "g++ -Wno-unused-result -D_CRT_SECURE_NO_WARNINGS -Wl,--stack,8388608",
                        ".GCC",
                    ),
                ],
                standards=[
                    ("-std=c++17", ".CPP17"),
                    ("-std=c++2a", ".CPP20"),
                ],
                optimizations=[("-O0", ".O0"), ("-O2", ".O2"), ("-O3", ".O3")],
                sanitizers=[("", ".NA")],
                auxfiles=auxfiles,
                mainfile=mainfile,
            ),
            gen(
                compilers=[
                    (
                        "cl.exe /EHsc /F8388608 /D_CRT_SECURE_NO_WARNINGS",
                        ".MSVC",
                    )
                ],
                standards=[
                    ("/std:c++17", ".CPP17"),
                    ("/std:c++20", ".CPP20"),
                ],
                optimizations=[("/Od", ".O0"), ("/O2", ".O2")],
                sanitizers=[("", ".NA")],
                auxfiles=auxfiles,
                mainfile=mainfile,
                omit_ms_style=True,
            ),
        ),
        "riscv64 Ubuntu": gen(
            compilers=[
                ("clang++ -Wno-unused-result", ".Clang"),
                ("g++ -Wno-unused-result", ".GCC"),
            ],
            standards=[
                ("-std=c++17", ".CPP17"),
                ("-std=c++2a", ".CPP20"),
            ],
            optimizations=[("-O0", ".O0"), ("-O2", ".O2"), ("-O3", ".O3")],
            sanitizers=[("", ".NA")],
            auxfiles=auxfiles,
            mainfile=mainfile,
        ),
        "arm64 MacOS": gen(
            compilers=[
                ("clang++ -Wno-unused-result", ".Clang"),
                ("g++-14 -Wno-unused-result", ".GCC14"),
            ],
            standards=[
                ("-std=c++17", ".CPP17"),
                ("-std=c++2a", ".CPP20"),
            ],
            optimizations=[("-O0", ".O0"), ("-O2", ".O2"), ("-O3", ".O3")],
            sanitizers=[("", ".NA")],
            auxfiles=auxfiles,
            mainfile=mainfile,
        ),
    }

    compile_commands_dict = {
        "x86_64 NOI Linux": config_map["x86_64 NOI Linux"][0],
        "x86_64 Ubuntu": config_map["x86_64 Ubuntu"][0],
        "x86_64 Alpine": config_map["x86_64 Alpine"][0],
        "x86_64 Windows": config_map["x86_64 Windows"][0],
        "riscv64 Ubuntu": config_map["riscv64 Ubuntu"][0],
        "arm64 MacOS": config_map["arm64 MacOS"][0],
    }

    compile_products_dict = {
        "x86_64 NOI Linux": config_map["x86_64 NOI Linux"][1],
        "x86_64 Ubuntu": config_map["x86_64 Ubuntu"][1],
        "x86_64 Alpine": config_map["x86_64 Alpine"][1],
        "x86_64 Windows": config_map["x86_64 Windows"][1],
        "riscv64 Ubuntu": config_map["riscv64 Ubuntu"][1],
        "arm64 MacOS": config_map["arm64 MacOS"][1],
    }

    compile_commands = compile_commands_dict[runs_on]
    compile_products = compile_products_dict[runs_on]

    return_status = {}
    this_file_looks_odd = False

    def check_config(compile_command, compile_product):
        printbuffer = ""  # Buffer the contents to print in the buffer
        fold_this_run = True
        looks_odd = False
        # Use per-config output file names so parallel jobs never overwrite
        # each other's test outputs.
        config_tag = compile_product[len(os.path.normpath(mainfile.split(".")[0])) :]
        # print("::group::" + incolor(BLUE, f"With config: {compile_product.split('/')[-1]}..."))
        # print(compile_command, end=' ')
        printbuffer += compile_command + " "
        result = subprocess.run(
            compile_command,
            shell=True,
            capture_output=True,
            env=msvc_env if ".MSVC." in compile_product else None,
        )
        if result.returncode != 0:
            looks_odd = True
            fold_this_run = False
            status_vector = [CE(result.returncode)]
            # print(status_vector[0].colored())
            printbuffer += status_vector[0].colored() + "\n"
            # print('  ---- Compile Stdout: ----')
            printbuffer += "  ---- Compile Stdout: ----\n"
            # print('\n'.join(list(map(lambda x: '  ' + x, result.stdout.decode().split('\n')))))
            printbuffer += (
                "\n".join(
                    list(map(lambda x: "  " + x, result.stdout.decode().split("\n")))
                )
                + "\n"
            )
            # print('  ---- Compile Stderr: ----')
            printbuffer += "  ---- Compile Stderr: ----\n"
            # print('\n'.join(list(map(lambda x: '  ' + x, result.stderr.decode().split('\n')))))
            printbuffer += (
                "\n".join(
                    list(map(lambda x: "  " + x, result.stderr.decode().split("\n")))
                )
                + "\n"
            )

        else:
            status_vector = [CompileOK()]
            # print(status_vector[0].colored())
            printbuffer += status_vector[0].colored() + "\n"
            if result.stdout or result.stderr:
                # print('  ---- Compile Stdout: ----')
                printbuffer += "  ---- Compile Stdout: ----\n"
                # print('\n'.join(list(map(lambda x: '  ' + x, result.stdout.decode().split('\n')))))
                printbuffer += (
                    "\n".join(
                        list(
                            map(lambda x: "  " + x, result.stdout.decode().split("\n"))
                        )
                    )
                    + "\n"
                )
                # print('  ---- Compile Stderr: ----')
                printbuffer += "  ---- Compile Stderr: ----\n"
                # print('\n'.join(list(map(lambda x: '  ' + x, result.stderr.decode().split('\n')))))
                printbuffer += (
                    "\n".join(
                        list(
                            map(lambda x: "  " + x, result.stderr.decode().split("\n"))
                        )
                    )
                    + "\n"
                )

            for e in examples:
                out_file = e.replace(".in", f"{config_tag}.out")
                # print(f'{compile_product} < {e} > {out_file}', end=' ')
                printbuffer += f"{compile_product} < {e} > {out_file}" + " "
                result = subprocess.run(
                    f"{os.path.join(os.path.curdir, compile_product)}",
                    capture_output=True,
                    input=open(e, "rb").read(),
                    shell=True,
                )
                with open(out_file, "wb") as f:
                    f.write(result.stdout)
                if result.returncode != 0:
                    looks_odd = True
                    fold_this_run = False
                    status_vector.append(RE(result.returncode))
                    # print(status_vector[-1].colored())
                    printbuffer += status_vector[-1].colored() + "\n"
                    # print('  ---- Execution Stdout: ----')
                    printbuffer += "  ---- Execution Stdout: ----\n"
                    # print('\n'.join(list(map(lambda x: '  ' + x, result.stdout.decode().split('\n')))))
                    printbuffer += (
                        "\n".join(
                            list(
                                map(
                                    lambda x: "  " + x,
                                    result.stdout.decode().split("\n"),
                                )
                            )
                        )
                        + "\n"
                    )
                    # print('  ---- Execution Stderr: ----')
                    printbuffer += "  ---- Execution Stderr: ----\n"
                    # print('\n'.join(list(map(lambda x: '  ' + x, result.stderr.decode().split('\n')))))
                    printbuffer += (
                        "\n".join(
                            list(
                                map(
                                    lambda x: "  " + x,
                                    result.stderr.decode().split("\n"),
                                )
                            )
                        )
                        + "\n"
                    )

                else:
                    # print(incolor(GREEN, 'OK'))
                    printbuffer += incolor(GREEN, "OK") + "\n"
                    # print(f'diff -b -B {out_file} {e.replace(".in", ".ans")}', end=' ')
                    printbuffer += f'diff -b -B {out_file} {e.replace(".in", ".ans")} '
                    result = subprocess.run(
                        f'diff -b -B {out_file} {e.replace(".in", ".ans")}',
                        capture_output=True,
                        shell=True,
                    )
                    if result.returncode != 0:
                        looks_odd = True
                        fold_this_run = False
                        status_vector.append(WA(result.returncode))
                    else:
                        status_vector.append(AC())
                    # print(status_vector[-1].colored())
                    printbuffer += status_vector[-1].colored() + "\n"
                    if result.returncode != 0:
                        # print('  ---- We expect: ----')
                        printbuffer += "  ---- We expect: ----\n"
                        # print('\n'.join(list(map(lambda x: '  ' + x, open(e.replace(".in", ".ans")).read().split('\n')))))
                        printbuffer += (
                            "\n".join(
                                list(
                                    map(
                                        lambda x: "  " + x,
                                        open(e.replace(".in", ".ans"))
                                        .read()
                                        .split("\n"),
                                    )
                                )
                            )
                            + "\n"
                        )
                        # print('  ---- We get: ----')
                        printbuffer += "  ---- We get: ----\n"
                        # print('\n'.join(list(map(lambda x: '  ' + x, open(out_file).read().split('\n')))))
                        printbuffer += (
                            "\n".join(
                                list(
                                    map(
                                        lambda x: "  " + x,
                                        open(out_file).read().split("\n"),
                                    )
                                )
                            )
                            + "\n"
                        )

        # print(f'{compile_product.split(os.path.pathsep)[-1]}: ', end='')
        printbuffer += f"{compile_product.split(os.path.pathsep)[-1]}: "
        for status in status_vector:
            # print(status.colored(), end='; ')
            printbuffer += status.colored() + "; "

        return printbuffer, fold_this_run, status_vector, looks_odd

    def check_config_with_cleanup(compile_command, compile_product):
        if ".MSVC." not in compile_product:
            return check_config(compile_command, compile_product)

        obj_dir = compile_product + ".obj"
        os.makedirs(obj_dir, exist_ok=True)
        try:
            return check_config(compile_command, compile_product)
        finally:
            shutil.rmtree(obj_dir, ignore_errors=True)

    # Compile and test configs in parallel, but print results sequentially in
    # config order so GitHub Actions log groups (::group::) stay intact.
    with ThreadPoolExecutor(max_workers=jobs) as executor:
        futures = [
            executor.submit(check_config_with_cleanup, compile_command, compile_product)
            for compile_command, compile_product in zip(
                compile_commands, compile_products
            )
        ]
        for compile_product, future in zip(compile_products, futures):
            printbuffer, fold_this_run, status_vector, looks_odd = future.result()
            if looks_odd:
                this_file_looks_odd = True
            if fold_this_run:
                print(
                    "::group::"
                    + incolor(BLUE, f"With config: {compile_product.split('/')[-1]}...")
                )
                print(printbuffer)
                print("\n::endgroup::")
            else:
                print(
                    incolor(RED, "✘ ")
                    + incolor(BLUE, f"With config: {compile_product.split('/')[-1]}...")
                )
                print(printbuffer)
                print("\n")
            return_status[compile_product] = status_vector

    print(incolor(BLUE, f"Result for {mainfile}: "))
    for key in return_status:
        print(f"-  {key}: ", end="")
        for status in return_status[key]:
            print(status.colored(), end="; ")
        print()
    if this_file_looks_odd:
        print(
            f"::error file={mainfile},title=Potential UB::Potential UB. Please take a look."
        )
    print()
    return this_file_looks_odd, return_status


cnt_ac, cnt_error = 0, 0
output = {}
for mainfile, auxfile, example, skiptest in zip(
    mainfiles, auxfiles, examples, skiptests
):
    this_file_looks_odd, return_status = ub_check(mainfile, auxfile, example, skiptest)
    output_status = {}
    for key in return_status:
        output_status[key] = [str(_) for _ in return_status[key]]
    output[mainfile] = output_status
    if this_file_looks_odd:
        cnt_error += 1
    else:
        cnt_ac += 1

with open("output.txt", "w") as f:
    f.write(str(output))

if cnt_error:
    print(
        f"UB-Check is completed, but we have found {cnt_error} files with potential UB. Call exit(1) to fail this job."
    )
    exit(1)
