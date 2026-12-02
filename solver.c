/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static uint32_t blk_addr(int idx, int b)
{
    return (uint32_t)idx << b;
}

static int all_cached(int n, int b)
{
    int i;
    cache_flush();
    for (i = 0; i < n; i++)
        cache_load(blk_addr(i, b));
    for (i = 0; i < n; i++)
        if (!cache_load(blk_addr(i, b)))
            return 0;
    return 1;
}

static int valid_E(int e)
{
    return e == 1 || e == 2 || e == 3 || e == 4 || e == 5 ||
           e == 6 || e == 8 || e == 12 || e == 16;
}

/* 判断 block c 与 block 0 是否同组：
   填满缓存 -> 读一个新块 SE+c -> 看 block 0 是否被换出。
   RANDOM 需要重复多次，只要有一次换出即判定同组。 */
static int same_set(int c, int SE, int b)
{
    int t, i;
    for (t = 0; t < 40; t++) {
        cache_flush();
        for (i = 0; i < SE; i++)
            cache_load(blk_addr(i, b));
        cache_load(blk_addr(SE + c, b));
        if (!cache_load(blk_addr(0, b)))
            return 1;
    }
    return 0;
}

void solve(void)
{
    int b, s, E, SE, S, j, c, lo, hi, mid, wa, policy, lru, fifo, logs, found;

    /* ---- 1. 块大小位数 b ---- */
    cache_flush();
    cache_load(0);
    b = 0;
    while (b < 31 && cache_load((uint32_t)1 << b))
        b++;

    /* ---- 2. 总行数 SE = 2^s * E ---- */
    lo = 1;
    while (lo <= 8192 && all_cached(lo, b))
        lo *= 2;
    hi = lo;
    lo = hi / 2;
    if (hi > 8192) {
        SE = 8192;
    } else {
        while (hi - lo > 1) {
            mid = lo + (hi - lo) / 2;
            if (all_cached(mid, b))
                lo = mid;
            else
                hi = mid;
        }
        SE = lo;
    }
    if (SE < 1) SE = 1;

    /* ---- 3. 拆分 S 与 E ---- */
    S = 0;
    E = 0;
    found = 0;
    for (s = 1; s <= 9 && !found; s++) {
        c = 1 << s;
        if (SE % c != 0) continue;
        if (!valid_E(SE / c)) continue;
        if (same_set(c, SE, b)) {
            S = c;
            E = SE / c;
            found = 1;
        }
    }
    if (!found) {
        for (s = 9; s >= 1; s--) {
            c = 1 << s;
            if (SE % c == 0 && valid_E(SE / c)) { S = c; E = SE / c; break; }
        }
    }
    if (S == 0) { S = 1; E = SE; }

    logs = 0;
    while ((1 << logs) < S)
        logs++;

    /* ---- 4. 写分配 ---- */
    cache_flush();
    cache_store(0);
    wa = cache_load(0);

    /* ---- 5. 替换策略 ---- */
    policy = POLICY_LRU;
    if (E > 1) {
        lru = 0;
        fifo = 0;
        for (c = 0; c < 200; c++) {
            cache_flush();
            for (j = 0; j < E; j++)
                cache_load(blk_addr(j * S, b));
            cache_load(blk_addr(0, b));
            cache_load(blk_addr(E * S, b));
            if (cache_load(blk_addr(0, b)))
                lru++;
            else
                fifo++;
        }
        if (lru == 200)
            policy = POLICY_LRU;
        else if (fifo == 200)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, logs, E, policy, wa);
}