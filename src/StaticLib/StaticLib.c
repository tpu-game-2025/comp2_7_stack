#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>
#include <stddef.h>                     // ptrdiff_t用
#include "../include/lib_func.h"


// mem_size の容量でスタック用のメモリを確保する
void initialize(STACK* s, size_t mem_size) {
	if (s == NULL) return;

	// ToDo: mem_sizeでメモリを確保しよう
	s->stack_pointer = NULL;
	s->stack_memory = NULL;
	s->end = NULL;

	// mem_sizeが(int)1個分もなければ確保しない
	size_t capacity = mem_size / sizeof(int);
	if (capacity == 0) return;

	// capacity * sizeof(int)でメモリを確保する。mem_size(int)では不安定だったので変更。
	s->stack_memory = (int*)malloc(capacity * sizeof(int));
	if (!s->stack_memory) return;      //NULLなら終了

	// 空スタックの状態｛ stack_pointerは先頭、endは最後の要素の次を指す。｝
	s->stack_pointer = s->stack_memory;
	s->end = s->stack_memory + (ptrdiff_t)capacity;
}


// 確保したメモリを解放する
void finalize(STACK* s){
	// ToDo: Initializeで確保したメモリを解放しよう
	// なければreturn
	if (!s) return;

	// 開放の後、NULL
	if (s->stack_memory) free(s->stack_memory);
	
	// NULLにして多重開放を安全にする
	s->stack_memory = NULL;
	s->stack_pointer = NULL;
	s->end = NULL;
}


// valの値をスタックに積む。実行の成否を返す
bool push(STACK* s, int val){
	// ToDo: valの値をスタックに保存しよう
	// NULLなら失敗
	if (!s) return false;
	if (!s->stack_memory || !s->end || !s->stack_pointer) return false;
	
	// 空きがなければ失敗
	if (s->stack_pointer >= s->end)return false;
	
	// 空きがあるので実行
	*(s->stack_pointer) = val;
	s->stack_pointer++;
	return true;               //成功
}


// addrから始まるnum個の整数をスタックに積む。実行の成否を返す
bool push_array(STACK* s, int* addr, int num){
	// ToDo: addrからはじまるnum個の整数をスタックに保存しよう
	// NULLなら失敗
	if (!s) return false;
	if (!addr) return false;
	if (num <= 0) return false;
	if (!s->stack_memory || !s->end || !s->stack_pointer) return false;

	// スタック内の空き要素数を計算
	// A(空き数) = end(末尾の次) - stack_pointer(現在積まれているトップの次)
	ptrdiff_t free_count = s->end - s->stack_pointer; 
	    //「ptrdiff_t」ポインタ差を表せる符号付き整数型(環境依存)。2つのポインタの差を測る。
		// {ptrdiff_t A(宣言扱い) = a - b }でbからaまでの間隔を計算できる。
		// (ex.)int a[10], *p = &a[7], *q = &a[2]; ptrdiff_t diff = p - q;{ diff = 5 }
	if (free_count < num) return false; //空きが足らなければ失敗

	// 配列の先頭addr[0]が最上位に来るようにする{ 配列末尾から先頭へ逆順でスタックに格納する }
	for (int i = num - 1; i >= 0; --i) {
		*(s->stack_pointer) = addr[i];
		s->stack_pointer++;
	}
	return true;
}

// スタックから一つの要素を取り出す
int pop(STACK* s){
	// ToDo: スタックの最上位の値を取り出して返そう
	// 不具合時は0を返す
	// なければreturn0を返す
	if (!s) return 0;
	if (!s->stack_memory || !s->end || !s->stack_pointer) return 0;

	// 空ならreturn0
	if (s->stack_pointer <= s->stack_memory) return 0;
	
	s->stack_pointer--;
	return *(s->stack_pointer);
}

// addrにスタックからnumの要素を取り出す。取り出せた個数を返す
int pop_array(STACK* s, int* addr, int num){
	// ToDo: スタックからnum個の値を取り出してaddrから始まるメモリに保存しよう
	// スタックにnum個の要素がたまっていなかったら、積まれている要素を返して、
	// 積んだ要素数を返り値として返そう
	// なければreturn0
	if (!s) return 0;
	if (!addr) return 0;
	if (num <= 0) return 0;
	if (!s->stack_memory || !s->end || !s->stack_pointer) return 0;

	// 現在の積んでいる数を計算
	// B(現在スタックに積まれている個数) = stack_pointer (積まれているトップの次) - stack_memory(先頭)
	ptrdiff_t stored = s->stack_pointer - s->stack_memory;
	if (stored <= 0) return 0;  //一つも積まれていないので終了

	// 実際に取り出せる数を代入
	int get_num = (stored < num) ? (int)stored : num;
	    // (積まれている数 < 欲しい数) True:storedを渡す / False:numを渡す

	// トップからget_num個取り出してaddr[]に格納
	for (int i = 0; i < get_num; ++i) { //スタックのpopをget_num回実行
		s->stack_pointer--;
		addr[i] = *(s->stack_pointer); //addr[]にはトップ(上)から順に値が代入される
	}
	// 取り出せた数を返す
	return get_num;
}