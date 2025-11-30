#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>

#include "../include/lib_func.h"


// mem_size の容量でスタック用のメモリを確保する
void initialize(STACK* s, size_t mem_size)
{
    if (s == NULL || mem_size == 0) return;

    // mem_size はバイト数で与えられる前提
    // int単位で扱うために必要な個数を算出
    size_t count = mem_size / sizeof(int);

    s->stack_memory = (int*)malloc(sizeof(int) * count);
    if (s->stack_memory == NULL) {
        s->stack_pointer = NULL;
        s->end = NULL;
        return;
    }

    // スタックは "下方向" に伸ばしていくイメージ
    s->end = s->stack_memory + count;  // 底（これ以上下に push できない）
    s->stack_pointer = s->end;         // 初期状態：空のため end = stack_pointer
}


// 確保したメモリを解放する
void finalize(STACK* s)
{
    if (s == NULL) return;
    if (s->stack_memory != NULL) {
        free(s->stack_memory);
    }
    s->stack_memory = NULL;
    s->stack_pointer = NULL;
    s->end = NULL;
}


// valの値をスタックに積む。実行の成否を返す
bool push(STACK* s, int val)
{
    if (s == NULL || s->stack_pointer == NULL) return false;

    // スタックが満杯
    if (s->stack_pointer == s->stack_memory) {
        return false;
    }

    // push は stack_pointer を 1つ上（アドレスが小さくなる方向）へ
    s->stack_pointer--;
    *(s->stack_pointer) = val;

    return true;
}


// addrから始まるnum個の整数をスタックに積む。実行の成否を返す
bool push_array(STACK* s, int* addr, int num)
{
    if (s == NULL || addr == NULL || num <= 0) return false;

    // num 個入るか？
    if (s->stack_pointer - num < s->stack_memory) {
        return false; // メモリ不足
    }

    // 上から順に積む（push と同じく下方向へ詰める）
    for (int i = 0; i < num; i++) {
        s->stack_pointer--;
        s->stack_pointer[0] = addr[i];
    }

    return true;
}


// スタックから一つの要素を取り出す
int pop(STACK* s)
{
    if (s == NULL || s->stack_pointer == NULL) return 0;

    // 空の場合
    if (s->stack_pointer == s->end) {
        return 0;
    }

    int val = *(s->stack_pointer);
    s->stack_pointer++;  // 上方向へ戻す（アドレス大 → 空きが増える）

    return val;
}


// addrにスタックからnumの要素を取り出す。取り出せた個数を返す
int pop_array(STACK* s, int* addr, int num)
{
    if (s == NULL || addr == NULL || num <= 0) return 0;

    int available = (int)(s->end - s->stack_pointer);
    int count = (available < num ? available : num);

    for (int i = 0; i < count; i++) {
        addr[i] = *(s->stack_pointer);
        s->stack_pointer++;
    }

    return count;
}
✅ 動作イメージ（あなたの図と一致）
diff
コードをコピーする
  ↓アドレス減少方向

+---------+ <- stack_memory (メモリ先頭)
|         |
+---------+
|         |
+---------+
|         |
+---------+ <- stack_pointer（pushでここが減る）
|   3     |
+---------+
|   2     |
+---------+
|   1     |
+---------+
|   0     |
+---------+ <- end（メモリ末尾）
