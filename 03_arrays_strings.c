// Масиви і рядки.
// Відмінність від JS: масив фіксованого розміру без .length,
// рядок — масив char із нулем '\0' у кінці, порівняння через strcmp.
#include <stdio.h>
#include <string.h>

int main(void) {
    int nums[5] = {10, 20, 30, 40, 50};
    int len = sizeof(nums) / sizeof(nums[0]);   // замість .length
    for (int i = 0; i < len; i++) printf("%d ", nums[i]);
    printf("\n");

    // nums[5] = 99;  // вихід за межі: компілятор не завадить, пам'ять зіпсується

    char name[16] = "STM32";                    // 5 символів + '\0'
    printf("%s, довжина %zu\n", name, strlen(name));      // 5

    char msg[32];
    snprintf(msg, sizeof(msg), "%s-%d", name, 401);       // безпечне «склеювання»
    printf("%s\n", msg);                                  // STM32-401

    if (strcmp(name, "STM32") == 0) printf("рядки однакові\n");
    return 0;
}
