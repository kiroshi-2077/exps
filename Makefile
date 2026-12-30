CC      ?= cc
CFLAGS  ?= -std=c11 -O1 -g -Wall
SAN     := -fsanitize=address,undefined -fno-omit-frame-pointer
BUILD   := build

# AArch64 汇编版使用 Apple 平台符号约定（下划线前缀），仅在 Apple Silicon macOS 上测试
ARCH := $(shell uname -m)
OS   := $(shell uname -s)
ifeq ($(OS)-$(ARCH),Darwin-arm64)
ASM_TEST := test-qsort-asm
endif

.PHONY: test test-rbt test-qsort-c test-qsort-asm clean

test: test-rbt test-qsort-c $(ASM_TEST)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/test_rbt: exp_rbt/test_rbt.c exp_rbt/rbt.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) -Wno-unused-function $< -o $@

$(BUILD)/test_qsort_c: exp_qsort/test_qsort.c exp_qsort/qsort.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@

$(BUILD)/test_qsort_asm: exp_qsort/test_qsort.c exp_qsort/qsort_asm.s | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

test-rbt: $(BUILD)/test_rbt
	./$<

test-qsort-c: $(BUILD)/test_qsort_c
	./$< qsort-c

test-qsort-asm: $(BUILD)/test_qsort_asm
	./$< qsort-asm

clean:
	rm -rf $(BUILD)
