#include <stdio.h>
#include <setjmp.h>

jmp_buf buf1, buf2; // Declaration of jump buffer

void f1();
void f2();
void f3();
void f4();
void f5();
void f6();
void f7();
void f8();

int main() {
    if (setjmp(buf1)) {
        printf("main() call f8()\n");
	f8();
    } else {
        printf("main() call f1\n");
        f1();
    }
    return 0;
}

void f1() {
    if (setjmp(buf2)) {
        printf("f1() call f5\n");
        f5();
    } else {
        printf("f1() call f2\n");
        f2();
    }
    return;
}

void f2() {
    printf("f2() call f3()\n");
    f3();
}

void f3() {
    printf("f3() call f4()\n");
    f4();
}

void f4() {
    printf("f4() jump to f1()\n");
    longjmp(buf2, 1);
}

void f5() {
    printf("f5() call f6()\n");
    f6();
}

void f6() {
    printf("f6() call f7()\n");
    f7();
}

void f7() {
    printf("f7() jump to main()\n");
    longjmp(buf1, 1);
}

void f8() {
    printf("f8() end\n");
}
