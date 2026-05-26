#include <stdio.h>
#include <string.h>

#define ITEMS_PER_STORE 5
#define STORE_COUNT 4
#define TOTAL_ITEMS (ITEMS_PER_STORE * STORE_COUNT)

typedef struct {
    char name[128];
    float price;
    int stock;
} Product;

static Product products[TOTAL_ITEMS];

static float loadMoney(void);
static void saveMoney(float pocketMoney);

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
}

static float loadMoney(void) {
    FILE *file = fopen("money.txt", "r");
    if (file == NULL) {
        /* If money.txt doesn't exist, create it with default balance */
        float defaultMoney = 500.00f;
        file = fopen("money.txt", "w");
        if (file != NULL) {
            fprintf(file, "%.2f\n", defaultMoney);
            fclose(file);
        }
        return defaultMoney;
    }

    float pocketMoney = 0.0f;
    if (fscanf(file, "%f", &pocketMoney) != 1) {
        pocketMoney = 500.00f;
    }
    fclose(file);
    return pocketMoney;
}

static void saveMoney(float pocketMoney) {
    FILE *file = fopen("money.txt", "w");
    if (file == NULL) {
        printf("Error saving money.txt!\n");
        return;
    }
    fprintf(file, "%.2f\n", pocketMoney);
    fclose(file);
}

static void loadProductsFromFile(void) {
    FILE *file = fopen("products.txt", "r");
    if (file == NULL) {
        printf("Error opening products.txt!\n");
        return;
    }

    int count = 0;
    while (count < TOTAL_ITEMS) {
        char line[256];
        if (!fgets(line, sizeof(line), file)) {
            break;
        }

        trim_newline(line);
        if (line[0] == '\0') continue;

        char name[128];
        float price = 0.0f;
        int stock = 0;

        /* products.txt line format: Name,Price,Stock */
        if (sscanf(line, "%127[^,],%f,%d", name, &price, &stock) != 3) {
            printf("Invalid line in products.txt: %s\n", line);
            continue;
        }

        strncpy(products[count].name, name, sizeof(products[count].name) - 1);
        products[count].name[sizeof(products[count].name) - 1] = '\0';
        products[count].price = price;
        products[count].stock = stock;
        count++;
    }

    fclose(file);

    if (count != TOTAL_ITEMS) {
        printf("Warning: loaded %d/%d products from products.txt\n", count, TOTAL_ITEMS);
    }
}

static void saveProductsToFile(void) {
    FILE *file = fopen("products.txt", "w");
    if (file == NULL) {
        printf("Error saving products.txt!\n");
        return;
    }

    for (int i = 0; i < TOTAL_ITEMS; i++) {
        fprintf(file, "%s,%.2f,%d\n", products[i].name, products[i].price, products[i].stock);
    }

    fclose(file);
}

void displayStores(void) {
    printf("\n==========================================\n");
    printf("               SELECT STORE            \n");
    printf("===========================================\n");
    printf("1. Soft Drinks Store\n");
    printf("2. Junk Foods Store\n");
    printf("3. Water Store\n");
    printf("4. Liquor Store\n");
    printf("5. Exit\n");
    printf("===========================================\n");
}

void saveToFile(char *product, int quantity, float total, float money, float change) {
    FILE *file = fopen("sales.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(file, "\n=========== RECEIPT ===========\n");
    fprintf(file, "Product : %s\n", product);
    fprintf(file, "Quantity: %d\n", quantity);
    fprintf(file, "Total   : PHP %.2f\n", total);
    fprintf(file, "Cash    : PHP %.2f\n", money);
    fprintf(file, "Change  : PHP %.2f\n", change);
    fprintf(file, "================================\n");

    fclose(file);
}

void printReceipt(char *product, int quantity, float total, float money, float change) {
    printf("\n=========== RECEIPT ===========\n");
    printf("Product : %s\n", product);
    printf("Quantity: %d\n", quantity);
    printf("Total   : PHP %.2f\n", total);
    printf("Cash    : PHP %.2f\n", money);
    printf("Change  : PHP %.2f\n", change);
    printf("================================\n");
    printf("Thank you for your purchase!\n\n");

    saveToFile(product, quantity, total, money, change);
}

int main() {
    loadProductsFromFile();
    float pocketMoney = loadMoney();

    int store, choice, quantity;
    float total, change;
    char buyAgain;

    char *product;

storeMenu:
    while (1) {
        displayStores();

        printf("Enter store number: ");
        if (scanf("%d", &store) != 1) {
            printf("\nInvalid input! Numbers only.\n");
            while (getchar() != '\n') {
            }
            continue;
        }

        if (store < 1 || store > 4) {
            printf("Exiting program...\n");
            break;
        }

        /* Map store -> product range inside products[] */
        int base = (store - 1) * ITEMS_PER_STORE;

productMenu:
        while (1) {
            printf("\nYour Balance: PHP %.2f\n", pocketMoney);

            printf("\n===========================================\n");
            printf("            AVAILABLE PRODUCTS       \n");
            printf("===========================================\n");

            for (int i = 0; i < ITEMS_PER_STORE; i++) {
                Product *p = &products[base + i];
                if (p->stock == 0) {
                    printf("%d. %s - OUT OF STOCK\n", i + 1, p->name);
                } else {
                    printf("%d. %s - PHP %.2f | Stock: %d\n", i + 1, p->name, p->price, p->stock);
                }
            }
            printf("\n===========================================\n");

            printf("0. Back to Store Menu\n");
            printf("\nEnter product number: ");
            scanf("%d", &choice);

            if (choice == 0) goto storeMenu;
            if (choice < 1 || choice > ITEMS_PER_STORE) {
                printf("Invalid product!\n");
                continue;
            }

            Product *selected = &products[base + (choice - 1)];

            if (selected->stock == 0) {
                int option;

                printf("\nTHE PRODUCT IS OUT OF STOCK!\n");
                printf("0. Cancel\n");
                printf("1. Choose another product\n");
                printf("2. Back to Store Menu\n");
                printf("Enter choice: ");
                scanf("%d", &option);

                if (option == 1) {
                    goto productMenu;
                } else if (option == 2) {
                    goto storeMenu;
                } else {
                    return 0;
                }
            }

quantityMenu:
            while (1) {
                printf("Enter quantity (0 = back): ");

                if (scanf("%d", &quantity) != 1) {
                    printf("\nInvalid input! Numbers only.\n");
                    while (getchar() != '\n') {
                    }
                    continue;
                }

                if (quantity == 0) goto productMenu;
                if (quantity < 0) {
                    printf("Invalid quantity!\n");
                    continue;
                }
                if (quantity > selected->stock) {
                    printf("Only %d available!\n", selected->stock);
                    continue;
                }

                total = selected->price * quantity;

                if (pocketMoney < total) {
                    printf("\nInsufficient money! Need PHP %.2f more\n", total - pocketMoney);
                    printf("Choose again!\n\n");
                    goto storeMenu;
                }

                float oldMoney = pocketMoney;

                product = selected->name;

                printf("\n===========================================");
                printf("\n       Previous Money: PHP %.2f\n", oldMoney);
                printf("   You Buy %s (%d pcs, PHP %.2f)\n", product, quantity, total);
                printf("===========================================\n");

                pocketMoney -= total;
                selected->stock -= quantity;

                /* Persist updated money + stock back to files */
                saveMoney(pocketMoney);
                saveProductsToFile();

                change = oldMoney - total;

                printf("\n       Remaining Money: PHP %.2f\n", pocketMoney);
                printf("   Remaining Stock: %s = %d pcs\n", product, selected->stock);
                printf("===========================================\n");
                printReceipt(product, quantity, total, oldMoney, change);

                printf("\nDo you want to buy again? (Y/N):  ");
                scanf(" %c", &buyAgain);

                if (buyAgain == 'Y' || buyAgain == 'y') {
                    goto storeMenu;
                } else {
                    printf("\nThank you for using the vending machine!\n");
                    return 0;
                }
            }
        }
    }

    return 0;
}

