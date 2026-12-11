from test.lib import cli, runner, random
from random import randint


def main():
    args = cli.args.parse_args()
    iter = args.iterations
    for _ in range(iter):
        stdin = []

        n = randint(1, 10**5)
        stdin.append(f"{n}")

        b = [randint(0, 1) for _ in range(n)]
        stdin.append(" ".join(map(str, b)))

        f = [randint(1, 32) for _ in range(n)]
        stdin.append(" ".join(map(str, f)))

        ed = random.rand_tree_edges(n)
        for a, b in ed:
            stdin.append(f"{a} {b}")

        q = randint(1, 10**5)
        stdin.append(f"{q}")

        for _ in range(q):
            a = randint(1, n)
            b = randint(1, n)
            stdin.append(f"{a} {b}")

        proc_ans, sol_ans = runner.run(args.program, args.solution, "\n".join(stdin))
        if proc_ans != sol_ans:
            print(proc_ans)
        assert proc_ans == sol_ans


if __name__ == "__main__":
    main()
