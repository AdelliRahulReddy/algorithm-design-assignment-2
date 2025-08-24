
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int min_int(int a, int b) { return (a < b) ? a : b; }

// DP with parent tracking; breakdown[] will be filled (coins in order from first to last)
// Caller must ensure breakdown has size at least n+1
int mincoins_with_breakdown(int d[], int k, int n, int breakdown[]) {
    if (n == 0) {
        if (breakdown) breakdown[0] = -1;
        return 0;
    }

    int *dp = (int*)malloc((n + 1) * sizeof(int));
    int *parent = (int*)malloc((n + 1) * sizeof(int));
    if (!dp || !parent) {
        fprintf(stderr, "Memory allocation failed\n");
        free(dp); free(parent);
        return -1;
    }

    dp[0] = 0;
    parent[0] = -1;
    for (int i = 1; i <= n; ++i) {
        dp[i] = INT_MAX;
        parent[i] = -1;
    }

    for (int amount = 1; amount <= n; ++amount) {
        for (int j = 0; j < k; ++j) {
            int coin = d[j];
            if (coin <= amount && dp[amount - coin] != INT_MAX) {
                if (dp[amount - coin] + 1 < dp[amount]) {
                    dp[amount] = dp[amount - coin] + 1;
                    parent[amount] = j; // store index of coin used
                }
            }
        }
    }

    int result = (dp[n] == INT_MAX) ? -1 : dp[n];

    // reconstruct if solution exists
    if (result != -1 && breakdown != NULL) {
        int cur = n;
        int idx = 0;
        // temp holds reversed coin sequence (last used -> first used)
        int *temp = (int*)malloc((result + 1) * sizeof(int));
        if (!temp) {
            fprintf(stderr, "Memory allocation failed\n");
            free(dp); free(parent);
            return result;
        }
        while (cur > 0 && parent[cur] != -1) {
            int coin_used = d[parent[cur]];
            temp[idx++] = coin_used;
            cur -= coin_used;
        }
        // reverse temp into breakdown so the coins appear in the order they sum to the amount
        for (int i = 0; i < idx; ++i) breakdown[i] = temp[idx - 1 - i];
        breakdown[idx] = -1;
        free(temp);
    } else if (breakdown != NULL) {
        breakdown[0] = -1;
    }

    free(dp);
    free(parent);
    return result;
}

// Simple greedy coin counter (assumes d[] sorted ascending). Returns -1 if cannot make change.
int greedy_count(int d[], int k, int n) {
    int count = 0;
    for (int i = k - 1; i >= 0 && n > 0; --i) {
        if (d[i] <= 0) continue;
        int take = n / d[i];
        count += take;
        n -= take * d[i];
    }
    return (n == 0) ? count : -1;
}

void print_breakdown(int breakdown[]) {
    if (!breakdown || breakdown[0] == -1) {
        printf(" (no breakdown)\n");
        return;
    }
    int i = 0;
    while (breakdown[i] != -1) {
        if (i) printf(" + ");
        printf("%d", breakdown[i]);
        ++i;
    }
    printf("\n");
}

int main(void) {
    printf("========================================\n");
    printf("PROBLEM 1: COIN CHANGE ALGORITHM SOLUTIONS\n");
    printf("========================================\n\n");
    
    // Part (a): denominations [1,5,10], min_coins(21)
    printf("PART (a) - Calculate min_coins(21) for denominations [1,5,10]\n");
    printf("--------------------------------------------------------\n");
    int d_specific[] = {1, 5, 10};
    int bd21[22];
    int res21 = mincoins_with_breakdown(d_specific, 3, 21, bd21);
    if (res21 == -1) {
        printf("No solution\n\n");
    } else {
        printf("Minimum coins: %d\nBreakdown: 21 = ", res21);
        print_breakdown(bd21);
        printf("\n");
    }

    // Verification examples
    printf("VERIFICATION OF GIVEN EXAMPLES:\n");
    printf("-------------------------------\n");
    int d1[] = {1,2,5,10};
    int bd23[24];
    int res23 = mincoins_with_breakdown(d1, 4, 23, bd23);
    printf("Example: d = [1,2,5,10], n = 23 -> min coins = %d, breakdown: 23 = ", res23);
    print_breakdown(bd23);
    printf("\n");

    int d2[] = {1,6,10};
    int bd18[19];
    int res18 = mincoins_with_breakdown(d2, 3, 18, bd18);
    printf("Example: d = [1,6,10], n = 18 -> min coins = %d, breakdown: 18 = ", res18);
    print_breakdown(bd18);
    printf("\n");

    // Part (c): Greedy counterexample for [1,6,10], amount 12
    printf("PART (c) - Greedy Algorithm Failure Proof\n");
    printf("------------------------------------------\n");
    int bd12[13];
    int res12 = mincoins_with_breakdown(d2, 3, 12, bd12);
    int greedy12 = greedy_count(d2, 3, 12);
    printf("Greedy counterexample (d = [1,6,10], n = 12)\n");
    printf("Optimal (DP) coins = %d, breakdown: 12 = ", res12);
    print_breakdown(bd12);
    printf("Greedy coins = %d (greedy would pick 10 + 1 + 1)\n", greedy12);
    printf("=> Greedy is suboptimal here.\n\n");

    // Part (d) & (e): General solver and C implementation
    printf("PARTS (d) & (e) - General Algorithm and C Implementation\n");
    printf("--------------------------------------------------------\n");
    printf("Function mincoins_with_breakdown() provides general solution\n");
    printf("for any denomination set with dynamic breakdown reconstruction.\n\n");

    // Interactive test: let user test custom denominations & amount
    char choice = 'n';
    printf("Would you like to test custom denominations and amount? (y/n): ");
    if (scanf(" %c", &choice) != 1) return 0;
    if (choice == 'y' || choice == 'Y') {
        int k;
        printf("Enter number of denominations k (<= 50): ");
        if (scanf("%d", &k) != 1 || k <= 0 || k > 50) {
            printf("Invalid k\n");
            return 0;
        }
        int *d = (int*)malloc(k * sizeof(int));
        if (!d) { printf("Memory error\n"); return 0; }
        printf("Enter %d denominations (positive integers), separated by space or newline:\n", k);
        for (int i = 0; i < k; ++i) scanf("%d", &d[i]);
        int n;
        printf("Enter amount n: ");
        scanf("%d", &n);
        int *bd = (int*)malloc((n + 1) * sizeof(int));
        if (!bd) { free(d); printf("Memory error\n"); return 0; }
        int ans = mincoins_with_breakdown(d, k, n, bd);
        if (ans == -1) {
            printf("Not possible to form %d with given denominations.\n", n);
        } else {
            printf("Minimum coins to form %d: %d\nBreakdown: %d = ", n, ans, n);
            print_breakdown(bd);
        }
        free(d);
        free(bd);
    }

    printf("========================================\n");
    printf("ALL TESTS COMPLETED SUCCESSFULLY!\n");
    printf("========================================\n");

    return 0;
}
