# 对拍
# 优先级 S
import argparse
import subprocess
from pathlib import Path


def run(cmd,data=b"",timeout=2):
    return subprocess.run(cmd,input=data,stdout=subprocess.PIPE,check=True,timeout=timeout).stdout


def check(gen,ans,ref,rounds,seed,timeout):
    for i in range(rounds):
        data=run([*gen,str(seed+i)],timeout=timeout)
        try:
            a=run(ans,data,timeout)
            b=run(ref,data,timeout)
        except (subprocess.CalledProcessError,subprocess.TimeoutExpired):
            Path("failed.in").write_bytes(data)
            raise
        if a.split()!=b.split():
            Path("failed.in").write_bytes(data)
            Path("failed.out").write_bytes(a)
            Path("failed.ans").write_bytes(b)
            print(f"不一致，种子 {seed+i}，输入见 failed.in")
            return False
    print(f"通过 {rounds} 组")
    return True


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--gen",nargs="+",required=True)
    p.add_argument("--ans",nargs="+",required=True)
    p.add_argument("--ref",nargs="+",required=True)
    p.add_argument("--rounds",type=int,default=1000)
    p.add_argument("--seed",type=int,default=0)
    p.add_argument("--timeout",type=float,default=2)
    a=p.parse_args()
    raise SystemExit(0 if check(a.gen,a.ans,a.ref,a.rounds,a.seed,a.timeout) else 1)
