import os
import re

# Older visits stored light at index 0 and dark at index 1. After inserting the
# automatic palette at index 0, remap those saved indexes before Material reads
# localStorage during initialization.
PALETTE_MIGRATION = """
<script>
(() => {
  try {
    const key = __md_scope.pathname + ".__palette";
    const p = JSON.parse(localStorage.getItem(key));
    if (!p?.color) return;

    if (p.index === 0 &&
        p.color.media === "(prefers-color-scheme: light)") {
      p.index = 1;
    } else if (p.index === 1 &&
               p.color.media === "(prefers-color-scheme: dark)") {
      p.index = 2;
    } else {
      return;
    }
    localStorage.setItem(key, JSON.stringify(p));
  } catch (_) {}
})();
</script>
"""


def _nav_math():
    raw_re = r"\\\((.+?)\\\)"
    target = r'<span class="arithmatex">\(\1\)</span>'
    r = re.compile(raw_re)
    def nav_math(s):
        return r.sub(target, s).replace(" <span", "&nbsp;<span").replace("</span> ", "</span>&nbsp;")
    return nav_math

def on_env(env, config, files, **kwargs):
    env.filters["nav_math"] = _nav_math()
    return env

def _inject_palette_migration(output):
    return output.replace("</head>", PALETTE_MIGRATION + "</head>", 1)

def on_post_page(output, page, config, **kwargs):
    return _inject_palette_migration(output)

def on_post_build(config, **kwargs):
    # 404.html is a theme static template, so on_post_page never sees it.
    path = os.path.join(config["site_dir"], "404.html")
    if not os.path.isfile(path):
        return
    with open(path, encoding="utf-8") as f:
        output = f.read()
    patched = _inject_palette_migration(output)
    if patched != output:
        with open(path, "w", encoding="utf-8") as f:
            f.write(patched)
