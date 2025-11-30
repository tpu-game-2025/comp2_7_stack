#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>
#include <stddef.h>   
#include "../include/lib_func.h"


// mem_size の容量でスタック用のメモリを確保する
void initialize(STACK* s, size_t mem_size)
{
	if (s == NULL) return;

	s->stack_pointer = NULL;
	s->stack_memory = NULL;
	s->end = NULL;

	size_t capacity = mem_size / sizeof(int);
	if (capacity == 0) return;

	s->stack_memory = (int*)malloc(capacity * sizeof(int));
	if (!s->stack_memory) return;      //NULLなら終了

	s->stack_pointer = s->stack_memory;
	s->end = s->stack_memory + (ptrdiff_t)capacity;
}


// 確保したメモリを解放する
void finalize(STACK* s)
{
	if (s == NULL) return;

	if (s->stack_memory != NULL)
	{
		free(s->stack_memory);
	}
	s->stack_memory = NULL;
	s->stack_pointer = NULL;
	s->end = NULL;
}


// valの値をスタックに積む。実行の成否を返す
bool push(STACK* s, int val)
{
	if (s == NULL) return false;

	if (s->stack_pointer >= s->end)
	{
		return false;
	}

	*s->stack_pointer = val;
	s->stack_pointer++;
	return true;
}


// addrから始まるnum個の整数をスタックに積む。実行の成否を返す
bool push_array(STACK* s, int* addr, int num)
{
	if (s == NULL || addr == NULL || num <= 0) return false;

	size_t stack_capacity = s->end - s->stack_pointer;

	if (stack_capacity < num)
		return false;

	for (int i = 0; i < num; i++)
	{
		s->stack_pointer[i] = addr[num - 1 - i];
	}

	s->stack_pointer += num;
	return true;
}

// スタックから一つの要素を取り出す
int pop(STACK* s)
{
	if (s == NULL) return 0;

	if (s->stack_pointer <= s->stack_memory) {
		return 0;
	}

	s->stack_pointer--;
	return *s->stack_pointer;
}

// addrにスタックからnumの要素を取り出す。取り出せた個数を返す
int pop_array(STACK* s, int* addr, int num)
{
	if (s == NULL || addr == NULL || num <= 0) return 0;

	size_t current_size = s->stack_pointer - s->stack_memory;

	int actual_pop_count = (num < current_size) ? num : (int)current_size;

	int* pop_start_addr = s->stack_pointer - actual_pop_count;

	s->stack_pointer = pop_start_addr;

	for (int i = 0; i < actual_pop_count; i++) {
		addr[i] = pop_start_addr[actual_pop_count - 1 - i];
	}

	return actual_pop_count;
}