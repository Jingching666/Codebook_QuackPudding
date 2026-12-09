# ---------- 0. Python 基礎語法 ----------
# 沒有分號、沒有大括號, 用「縮排」(4 空白) 表示區塊, 行尾要冒號 :
# 註解用 #, 不用宣告型別, 變數直接賦值; 整數不會溢位
x = 5; y = 2.5; s = "abc"; ok = True        # int / float / str / bool (True False 首字大寫)
x // 2      # 整數除法 (C++ 的 /); x / 2 是浮點除法 (結果 float)!
x % 3; x ** 2                               # 取餘 / 次方 (不是 ^, ^ 是 XOR)
x += 1                                      # 沒有 x++ / x--
a, b = b, a                                 # 直接交換
a, b = map(int, input().split())           # 一行讀多個數
# 邏輯運算用 and / or / not (不是 && || !), 例: if a > 0 and not b: ...
if x > 0: pass
elif x == 0: pass
else: pass
for i in range(n): pass                     # i = 0..n-1
for i in range(l, r): pass                  # l..r-1
for i in range(n - 1, -1, -1): pass         # 倒著 n-1..0
for v in a: pass                            # 直接走訪元素
for i, v in enumerate(a): pass              # 同時取索引與值
while cond: pass                            # break / continue 同 C++
def f(a, b=0): return a + b                 # 函式; 可有預設參數
lam = lambda x: x * 2                       # 匿名函式
# 全域變數在函式內要修改時需寫 global x

# ---------- 1. list (= 動態陣列 vector) ----------
a = []                                      # 空 list
a = [0] * n                                 # 長度 n 全 0
a = [1, 2, 3]
len(a)                                      # 長度 (size)
a.append(x)                                 # push_back
a.pop()                                     # pop_back, 並回傳該值
a.pop(i)                                    # 刪第 i 個 (O(n))
a.insert(i, x)                              # 在位置 i 插入 (O(n))
a.remove(x)                                 # 刪第一個值為 x 的
a.index(x); a.count(x); x in a              # 找位置 / 計數 / 是否存在 (都 O(n))
a.extend(b); a + b                          # 合併
a.sort(); a.reverse()                       # 原地排序 / 反轉
a[0]; a[-1]                                 # 第一個 / 最後一個 (負數從尾端算)
a[l:r]                                      # 切片 [l, r), 會複製
b = a[:]                                    # 複製 (b = a 只是同一份!)
# 二維陣列 n 列 m 行 (一定要用這種寫法)
g = [[0] * m for _ in range(n)]             # g[i][j]
# 錯誤寫法: [[0]*m]*n  -> 每列是同一個 list, 改一個全變
g = [list(map(int, input().split())) for _ in range(n)]   # 讀 n 列
# 三維: [[[0]*k for _ in range(m)] for _ in range(n)]
# 字串是不可變的, 要改字元先 t = list(s); 改完 "".join(t)
# tuple: (1, 2) 不可變, 可當 dict 的 key / 放進 set; 用於座標很方便
# dict: d = {}; d[key] = v; key in d; len(d)   (= unordered_map)
# set: st = set(); st.add(x); x in st; len(st) (= unordered_set)
# 常見轉換: str(5) / int("5") / float("2.5") / list("abc") / ord('a') / chr(97)
# 其他內建: len / sum / min / max / abs / sorted / reversed / range / round(x)

# ---------- 輸入輸出 ----------
import sys
input = sys.stdin.readline                 # 快速讀一行 (含 \n)
n = int(input()); a = list(map(int, input().split()))
data = sys.stdin.buffer.read().split()     # 一次讀全部 token (最快)
sys.setrecursionlimit(10**6)               # 遞迴深度
sys.set_int_max_str_digits(0)              # 大數轉字串不限位數 (3.11+, 否則超過4300位會 error)
print(*a)                                  # 以空白隔開輸出
print(f"{x:.6f}")                          # 小數輸出 6 位
sys.stdout.write("\n".join(map(str, a)))   # 大量輸出

# ---------- 大數 (int 無上限) ----------
a = 10**100; b = 2**1000
a + b, a - b, a * b                        # 直接運算
a // b, a % b, divmod(a, b)                # 整除 / 取餘 (負數向下取整: -7//2 = -4)
pow(a, e, m)                               # 快速冪取模
pow(a, -1, m)                              # 模逆元 (3.8+, 需互質)
abs(a); a.bit_length()                     # 絕對值 / 二進位長度
int("123456789"*50)                        # 字串轉大數
int("ff", 16); int("101", 2)               # 其他進位轉十進位
bin(a); hex(a); oct(a)                     # 轉進位字串 (含 0b/0x 前綴)
format(a, "b"); format(a, "x")             # 不含前綴
str(a)                                     # 十進位字串, len(str(a)) 為位數

# ---------- math ----------
import math
math.gcd(a, b); math.lcm(a, b)             # 可傳多個: math.gcd(*lst)
math.isqrt(n)                              # 整數開根號 (大數正確, 不要用 sqrt)
math.comb(n, k); math.perm(n, k)           # 組合 / 排列 (大數精確)
math.factorial(n)                          # 階乘
math.floor(x); math.ceil(x)                # 浮點取整
math.log(x); math.log2(x); math.log10(x)
math.sin; math.cos; math.atan2(y, x); math.hypot(x, y); math.pi
math.inf; math.isclose(a, b)

# ---------- 分數 / 高精度小數 ----------
from fractions import Fraction
f = Fraction(1, 3) + Fraction(1, 6)        # 精確分數, 自動約分
f.numerator, f.denominator
from decimal import Decimal, getcontext
getcontext().prec = 100                    # 有效位數
Decimal(1) / Decimal(7); Decimal(2).sqrt() # 高精度小數

# ---------- 字串 ----------
s.split(); s.split(","); s.strip(); ",".join(lst)
s.find(t)                                  # 第一次出現, 找不到 -1
s.count(t)                                 # 不重疊出現次數
s.replace(x, y); s.upper(); s.lower(); s[::-1]  # 反轉
s.startswith(t); s.endswith(t); s.isdigit(); s.isalpha()
ord('a'); chr(97)                          # 字元 <-> ASCII
s.zfill(5); s.ljust(5); s.rjust(5)         # 補零 / 對齊
import re
re.findall(r"\d+", s)                      # 找所有數字
re.sub(r"\s+", " ", s)                     # 正則取代
re.split(r"[,; ]+", s)                     # 正則切割

# ---------- 排序 / 搜尋 ----------
a.sort(key=lambda x: (x[0], -x[1]))        # 多鍵排序 (原地)
b = sorted(a, reverse=True)                # 回傳新 list
import bisect
bisect.bisect_left(a, x)                   # 第一個 >= x 的位置 (a 需已排序)
bisect.bisect_right(a, x)                  # 第一個 > x 的位置
bisect.insort(a, x)                        # 插入並保持排序
sum(a); min(a); max(a, key=len); any(a); all(a)
list(zip(a, b)); list(enumerate(a)); list(map(int, s))
list(reversed(a)); sorted(set(a))          # 去重排序

# ---------- 資料結構 ----------
from collections import deque, defaultdict, Counter, OrderedDict
dq = deque(); dq.append(x); dq.appendleft(x); dq.pop(); dq.popleft()
d = defaultdict(int); d2 = defaultdict(list)   # 預設值字典
c = Counter(a); c.most_common(3); c[x]         # 計數
import heapq
h = []; heapq.heappush(h, x); heapq.heappop(h)  # 最小堆 (最大堆存 -x)
heapq.heapify(a); heapq.nlargest(k, a); heapq.nsmallest(k, a)
st = set(a); st.add(x); st.discard(x); st & st2; st | st2; st - st2
d.items(); d.keys(); d.values(); d.get(k, 0); d.pop(k, None)

# ---------- 枚舉 / 迭代 ----------
from itertools import permutations, combinations, product, accumulate, groupby
list(permutations(a, 2))                   # 排列
list(combinations(a, 2))                   # 組合
list(product("ab", repeat=3))              # 笛卡兒積
list(accumulate(a))                        # 前綴和
[list(g) for k, g in groupby(sorted(a))]   # 分組 (需先排序)

# ---------- 記憶化 / 其他 ----------
from functools import lru_cache, reduce, cmp_to_key
@lru_cache(None)                           # 遞迴記憶化 (參數需 hashable)
def f(x): pass
reduce(lambda x, y: x * y, a)              # 累積運算
a.sort(key=cmp_to_key(lambda x, y: x - y)) # 自訂比較函式
grid = [[0] * m for _ in range(n)]         # 二維陣列 (不要 [[0]*m]*n)
a[::-1]; a[l:r]; a[::2]                    # 切片
a, b = b, a                                # 交換
INF = float('inf')
import random; random.randint(1, 10); random.shuffle(a)
# 多組測資: for _ in range(int(input())): ...
