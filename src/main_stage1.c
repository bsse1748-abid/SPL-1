#include <stdio.h>
#include "graph.h"
#include "utils.h"

/* Everything the program remembers while it runs. */
typedef struct {
    Network net;
} App;

static int ask_yes_no(const char *prompt) {
    return read_int(prompt, 0, 1);
}

/* ---------------------------------------------------------------- */
/*  1. Network                                                       */
/* ---------------------------------------------------------------- */

static void menu_network(App *app) {
    int choice;

    do {
        printf("\n--- Network ---\n");
        printf("  1. Add router\n");
        printf("  2. Remove router\n");
        printf("  3. Add link\n");
        printf("  4. Remove link\n");
        printf("  5. Display network and topology\n");
        printf("  6. Load sample network (R1-R5)\n");
        printf("  7. Clear the whole network\n");
        printf("  0. Back\n");
        choice = read_int("Choose an option: ", 0, 7);

        switch (choice) {
        case 1: {
            char name[NAME_LEN];
            read_string("Router name: ", name, NAME_LEN);
            if (add_router(&app->net, name) != -1) {
                printf("Router %s added.\n", name);
            }
            break;
        }
        case 2: {
            char name[NAME_LEN];
            read_string("Router to remove: ", name, NAME_LEN);
            if (remove_router(&app->net, name)) {
                printf("Router %s and all its links removed.\n", name);
            }
            break;
        }
        case 3: {
            char a[NAME_LEN], b[NAME_LEN];
            read_string("First router: ", a, NAME_LEN);
            read_string("Second router: ", b, NAME_LEN);
            int cost = read_int("Link cost (1-1000): ", 1, MAX_COST);
            if (add_link(&app->net, a, b, cost)) {
                printf("Link %s <-> %s saved with cost %d.\n", a, b, cost);
            }
            break;
        }
        case 4: {
            char a[NAME_LEN], b[NAME_LEN];
            read_string("First router: ", a, NAME_LEN);
            read_string("Second router: ", b, NAME_LEN);
            if (remove_link(&app->net, a, b)) {
                printf("Link %s <-> %s removed.\n", a, b);
            }
            break;
        }
        case 5:
            display_network(&app->net);
            break;
        case 6:
            load_sample_network(&app->net);
            printf("Sample network loaded.\n");
            break;
        case 7:
            if (ask_yes_no("Remove every router and link? 1 = yes, 0 = no: ")) {
                init_network(&app->net);
                printf("Network cleared.\n");
            }
            break;
        default:
            break;
        }
    } while (choice != 0);
}

/* ---------------------------------------------------------------- */
/*  main menu                                                        */
/* ---------------------------------------------------------------- */

int main(void) {
    App app;
    int choice;

    init_network(&app.net);

    do {
        printf("\n========== Network Routing Simulator ==========\n");
        printf("  Network: %d routers, %d links\n", app.net.count,
               count_links(&app.net));
        printf("-----------------------------------------------\n");
        printf("  1. Network   (routers, links)\n");
        printf("  0. Exit\n");
        printf("===============================================\n");
        choice = read_int("Choose an option: ", 0, 1);

        switch (choice) {
        case 1: menu_network(&app);  break;
        case 0: printf("Goodbye!\n"); break;
        default: break;
        }
    } while (choice != 0);

    return 0;
}
