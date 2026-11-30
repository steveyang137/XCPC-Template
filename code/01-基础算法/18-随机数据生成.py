# 随机数据生成
# 优先级 S
import random
import sys


def gen(seed):
    rng=random.Random(seed)
    n=rng.randint(1,20)
    print(n)
    print(*(rng.randint(-100,100) for _ in range(n)))


if __name__=="__main__":
    gen(int(sys.argv[1]) if len(sys.argv)>1 else 0)
