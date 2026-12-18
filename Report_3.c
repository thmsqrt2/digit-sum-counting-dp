#include <stdio.h>
#include <string.h>

#define MAX_SUM 81

long long countNumbers(long long N, int S)
{
    char num[20];
    sprintf(num, "%lld", N);
    int len = strlen(num);

    long long dp[2][MAX_SUM + 1] = {0};
    dp[1][0] = 1;

    for (int pos = 0; pos < len; pos++)
    {
        long long nextDP[2][MAX_SUM + 1] = {0};
        int currentDigit = num[pos] - '0';

        for (int tight = 0; tight <= 1; tight++)
        {
            for (int sum = 0; sum <= S; sum++)
            {
                if (dp[tight][sum] == 0)
                    continue;
                int limit = tight ? currentDigit : 9;
                for (int d = 0; d <= limit; d++)
                {
                    int newSum = sum + d;
                    if (newSum <= S)
                    {
                        int newTight = tight && (d == currentDigit);
                        nextDP[newTight][newSum] += dp[tight][sum];
                    }
                }
            }
        }

        // Update DP table
        memcpy(dp, nextDP, sizeof(dp));
    }

    return dp[0][S] + dp[1][S];
}

int main()
{
    FILE *fp;
    long long L, R;
    int S;

    fp = fopen("input.txt", "r");
    fscanf(fp, "%lld %lld %d", &L, &R, &S);
    fclose(fp);

    long long countR = countNumbers(R, S);
    long long countL = countNumbers(L - 1, S);

    long long result = countR - countL;
    printf("Count: %lld\n", result);

    return 0;
}
