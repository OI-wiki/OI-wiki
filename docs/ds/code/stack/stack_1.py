import sys

# --8<-- [start:example161]
N = 100005
st = [0] * N
# st[0] 表示栈中元素的数量，也是栈顶下标


def push(x):
    if st[0] < N - 1:
        st[0] += 1
        st[st[0]] = x


# 取栈顶前应保证栈非空
def top():
    return st[st[0]]


def pop():
    if st[0]:
        st[0] -= 1


def clear():
    st[0] = 0


# --8<-- [end:example161]

for line in sys.stdin:
    op, *args = line.split()
    if op == "push":
        push(int(args[0]))
    elif op == "pop":
        pop()
    elif op == "clear":
        clear()
    print(st[0], top() if st[0] else "empty")
