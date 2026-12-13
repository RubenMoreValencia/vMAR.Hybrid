#include <vmar_hybrid/hybrid.h>
#include <stdio.h>
int main(void) {
    if (vmar_hybrid_workspace_required(2) != 16U) return 1;
    puts("installed Hybrid consumer PASS");
    return 0;
}
