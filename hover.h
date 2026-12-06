/*
 * カーソルとバルーンの距離 → ホバー時の可視係数。
 * ramrise.c と単体テストで共有する。Windows 非依存。
 */
#ifndef RAMRISE_HOVER_H
#define RAMRISE_HOVER_H

#include <math.h>

#define RR_HOVER_VIS       0.35
#define RR_HOVER_RANGE_DEF 96
#define RR_HOVER_RANGE_MAX 400

/* 点 (x,y) から半開区間の矩形 [l,r) × [t,b) までの距離。中または辺上なら 0。 */
static double RrDistToRect(int x, int y, int l, int t, int r, int b)
{
    int dx = 0, dy = 0;
    if (x < l) dx = l - x;
    else if (x >= r) dx = x - r + 1;
    if (y < t) dy = t - y;
    else if (y >= b) dy = y - b + 1;
    if (dx == 0) return (double)dy;
    if (dy == 0) return (double)dx;
    return sqrt((double)dx * dx + (double)dy * dy);
}

/* 距離 0 で RR_HOVER_VIS、距離が range 以上で 1。range <= 0 なら乗ったときだけ薄くする。 */
static double RrHoverFactor(double distance, int range)
{
    if (range <= 0)
        return distance <= 0 ? RR_HOVER_VIS : 1.0;
    if (distance <= 0) return RR_HOVER_VIS;
    if (distance >= (double)range) return 1.0;
    return RR_HOVER_VIS + (1.0 - RR_HOVER_VIS) * (distance / (double)range);
}

#endif
