#include <stdio.h>
#include <string.h>

#define MAX_MENU 6
#define MAX_ORDER 50
#define TAX_RATE 0.05

typedef struct {
    int id;
    char name[40];
    double price;
} MenuItem;

typedef struct {
    char name[40];
    int quantity;
    double unit_price;
    double line_total;
} OrderItem;

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Pointer to a MenuItem (const pointer to read-only item) */
static void print_single_menu_item(const MenuItem *item) {
    printf("%-4d %-28s $%9.2f\n", item->id, item->name, item->price);
}

/* Array of MenuItem structs + string formatting */
static void print_menu(const MenuItem menu[], int count) {
    int i;
    char header[60];

    strcpy(header, "CAFE MENU");
    printf("\n==================== %s ====================\n", header);
    printf("%-4s %-28s %10s\n", "ID", "Item", "Price");
    printf("---------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        print_single_menu_item(&menu[i]);
    }

    printf("===================================================\n");
}

/* Uses pointers to update subtotal, tax, and grand_total in caller */
static void calculate_totals(const OrderItem orders[], int order_count,
                             double *subtotal, double *tax, double *grand_total) {
    int i;
    const OrderItem *ptr = orders;

    *subtotal = 0.0;
    for (i = 0; i < order_count; i++) {
        *subtotal += (ptr + i)->line_total;
    }

    *tax = (*subtotal) * TAX_RATE;
    *grand_total = (*subtotal) + (*tax);
}

/* String copy/concatenation + pointer to order array */
static void add_order_line(OrderItem *orders, int *order_count,
                           const MenuItem *selected, int qty) {
    OrderItem *current = orders + (*order_count);
    char label[40];

    strcpy(label, selected->name);
    strcpy(current->name, label);
    current->quantity = qty;
    current->unit_price = selected->price;
    current->line_total = selected->price * qty;

    (*order_count)++;
}

static void print_receipt(const OrderItem *orders, int order_count) {
    int i;
    double subtotal;
    double tax;
    double grand_total;
    char greeting[80];

    calculate_totals(orders, order_count, &subtotal, &tax, &grand_total);

    printf("\n==================== RECEIPT ====================\n");
    printf("%-22s %5s %8s %10s\n", "Item", "Qty", "Price", "Total");
    printf("---------------------------------------------------\n");

    for (i = 0; i < order_count; i++) {
        const OrderItem *line = orders + i;
        printf("%-22s %5d $%7.2f $%9.2f\n",
               line->name,
               line->quantity,
               line->unit_price,
               line->line_total);
    }

    printf("---------------------------------------------------\n");
    printf("%-37s $%9.2f\n", "Subtotal:", subtotal);
    printf("%-37s $%9.2f\n", "Tax (5%):", tax);
    printf("%-37s $%9.2f\n", "Grand Total:", grand_total);
    printf("===================================================\n");

    strcpy(greeting, "Thank you for visiting");
    strcat(greeting, "! Enjoy your order.");
    printf("%s\n\n", greeting);
}

int main(void) {
    MenuItem menu[MAX_MENU] = {
        {1, "Espresso", 2.50},
        {2, "Cappuccino", 3.75},
        {3, "Iced Latte", 4.25},
        {4, "Matcha Latte", 4.50},
        {5, "Butter Croissant", 3.00},
        {6, "Blueberry Muffin", 2.75}
    };

    OrderItem orders[MAX_ORDER];
    int order_count = 0;
    int choice;
    int qty;
    const MenuItem *selected_ptr;
    char welcome_msg[60] = "Welcome to the Cozy Corner Cafe!";

    printf("%s\n", welcome_msg);

    while (1) {
        print_menu(menu, MAX_MENU);
        printf("Enter item ID to order (0 to finish): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > MAX_MENU) {
            printf("Invalid item ID. Please choose between 1 and %d.\n", MAX_MENU);
            continue;
        }

        selected_ptr = &menu[choice - 1];

        printf("Enter quantity for %s: ", selected_ptr->name);
        if (scanf("%d", &qty) != 1 || qty <= 0) {
            printf("Please enter a positive quantity.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        if (order_count >= MAX_ORDER) {
            printf("Order limit reached (%d items).\n", MAX_ORDER);
            break;
        }

        add_order_line(orders, &order_count, selected_ptr, qty);
        printf("Added %d x %s ($%.2f)\n",
               qty, selected_ptr->name, selected_ptr->price * qty);
    }

    if (order_count == 0) {
        printf("\nNo items ordered. Goodbye!\n");
    } else {
        print_receipt(orders, order_count);
    }

    return 0;
}
