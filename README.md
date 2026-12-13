# Cafe Ordering System

A menu-driven C project to display cafe items, take customer orders, calculate item totals and tax, and generate an itemized bill.

C Programming Project (U25RCSG01)

## Problem Statement

Handling cafe orders and calculating bills manually during rush hours is slow and prone to arithmetic errors. This program automates menu display, records multi-item customer orders, computes subtotals with tax, and prints formatted receipts cleanly.

## Features

* Display a formatted cafe menu with item IDs, names, and prices
* Take customer orders with item selection and quantity tracking (up to `MAX_ORDER = 50`)
* Automatic calculation of line totals, subtotal, 5% tax, and grand total
* Input buffer handling to prevent skipped prompts during consecutive entries
* **Unique feature: Itemized Receipt Generator** prints a clean, column-aligned summary of the entire order with exact tax breakdown

## Preview

When you run the program, it displays the cafe menu:

==================== CAFE MENU ====================
ID   Item                              Price
---------------------------------------------------
1    Espresso                          $3.50
2    Cappuccino                        $4.25
3    Cold Brew                         $4.00
4    Croissant                         $3.00
5    Chocolate Muffin                  $3.25
6    Grilled Sandwich                  $5.50
===================================================

**Taking an order**
Enter item ID (0 to finish): 2
Enter quantity: 2
Added: Cappuccino x2 ($8.50)

Enter item ID (0 to finish): 4
Enter quantity: 1
Added: Croissant x1 ($3.00)

Enter item ID (0 to finish): 0

**Bill summary**
================== ORDER SUMMARY ==================
Item                         Qty      Price    Total
----------------------------------------------------
Cappuccino                   2        $4.25    $8.50
Croissant                    1        $3.00    $3.00
----------------------------------------------------
Subtotal                                      $11.50
Tax (5%)                                       $0.58
Grand Total                                   $12.08
====================================================

## Algorithm
1. Start and initialize the cafe menu array (MenuItem).
2. Display the formatted cafe menu to the user.
3. Prompt the user to select an item ID and enter the quantity.
4. If the choice is 0, proceed to billing; otherwise validate the ID, compute line_total, and store it in the OrderItem array.
5. Repeat steps 3–4 until the user finishes ordering or reaches MAX_ORDER.
6. Calculate subtotal, tax (5%), and grand_total using pointers.
7. Display the final itemized bill and stop.

## C Concepts Used
| Concept | Use in this project |
| :--- | :--- |
| Arrays | Storing `MenuItem` list and customer `OrderItem` entries |
| Functions | Modular menu display, buffer clearing, and bill calculation |
| Pointers | Passing `MenuItem` read-only pointers and updating `subtotal`, `tax`, and `grand_total` in caller |
| Structures | `MenuItem` and `OrderItem` |
| Strings | Item names, headers, and formatted table alignment (`<string.h>`) |
| `static` | Internal helper functions (`print_menu`, `calculate_totals`, `clear_input_buffer`) |
| Macros (`#define`) | Configurable `MAX_MENU`, `MAX_ORDER`, and `TAX_RATE` constants |

## Files and Team
## Files and Team

| Member | Module | File |
| :--- | :--- | :--- |
| Aafreeda M (Team Lead) | Menu display and billing calculations | `[menu_bill.c]` |
| Afritha F | Order intake and validation | `[order.c]` |
| Gurudarshini | Receipt formatting / file export | `[receipt.c]` |
| Hasvitha | Main driver and integration | `[main.c]` |

`main.c` contains the main program flow and `[cafe.h]` contains the shared structures and function declarations.
