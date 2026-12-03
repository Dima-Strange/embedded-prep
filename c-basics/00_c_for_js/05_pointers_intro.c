// Вказівники: передача за значенням і за адресою.
//   int *p   — p є вказівником на int
//   &value   — адреса змінної
//   *p       — значення за адресою
#include <stdio.h>

// Компілятор з -Wall попередить, що x «set but not used» — і він правий:
// зміна копії ні на що не впливає. Це і є суть прикладу.
void try_change(int x)     { x = 100; }    // змінює копію
void really_change(int *x) { *x = 100; }   // змінює оригінал за адресою

int main(void) {
    int value = 5;
    try_change(value);
    printf("після try_change: %d\n", value);      // 5
    really_change(&value);
    printf("після really_change: %d\n", value);   // 100

    int *p = &value;
    printf("значення за адресою p: %d\n", *p);    // 100

    int *nothing = NULL;                          // як null у JS
    if (nothing != NULL) printf("%d\n", *nothing); // *NULL = падіння програми
    else printf("вказівник порожній, розіменовувати не можна\n");
    return 0;
}
