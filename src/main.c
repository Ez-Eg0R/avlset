#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {

    AvlSet *set = avlset_create();
    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }

    char cmd[32];
    int status = EXIT_SUCCESS;

    while (scanf("%31s", cmd) == 1) {
        if(strcmp(cmd, "INSERT")==0) {
            int32_t x; scanf("%d", &x);
            avlset_insert(set, x);
        }
        else if (strcmp(cmd, "DELETE") == 0) {
            int32_t x; scanf("%d", &x);
            avlset_delete(set, x);
        }    
        else if (strcmp(cmd, "EXISTS") == 0) {
            int32_t x; scanf("%d", &x);
            if (avlset_exists(set, x)) {
                printf("true\n");
            } else {
                printf("false\n");
            }
        }
        else if (strcmp(cmd, "NEXT") == 0) {
            int32_t x; scanf("%d", &x);
            int32_t res;
            if (avlset_next(set, x, &res))  printf("%d\n", res);
            else                            printf("none\n");
        }
        else if (strcmp(cmd, "PREV") == 0) {
            int32_t x; scanf("%d", &x);
            int32_t res;
            if (avlset_prev(set, x, &res))  printf("%d\n", res);
            else                            printf("none\n");
        }
        else if (strcmp(cmd, "KTH") == 0) {
            uint32_t k; scanf("%u", &k);
            int32_t res;
            if (avlset_kth(set, k, &res)) printf("%d\n", res);
            else                          printf("none\n");
        }
        else if (strcmp(cmd, "RANK") == 0) {
            int32_t x; scanf("%d", &x);
            printf("%u\n", avlset_rank(set, x));
        }
        else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            int32_t l, r; scanf("%d %d", &l, &r);
            printf("%u\n", avlset_range_count(set, l, r));
        }
        else if (strcmp(cmd, "RANGE_SUM") == 0) {
            int32_t l, r; scanf("%d %d", &l, &r);
            printf("%lld\n", (long long)avlset_range_sum(set, l, r));
        }
        else if (strcmp(cmd, "DELETE_RANGE") == 0) {
            int32_t l, r; scanf("%d %d", &l, &r);
            avlset_delete_range(set, l, r);
        }

    }
    avlset_destroy(set);
    return status;
}
