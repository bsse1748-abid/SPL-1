#include <stdio.h>
#include "graph.h"
#include "utils.h"
#include "dijkstra.h"
#include "traversal.h"
#include "routing_table.h"
#include "visualization.h"

/* Everything the program remembers while it runs. */
typedef struct {
    Network net;
    RoutingTables tables;
} App;

/* Recompute every routing table. Called after each change to the network. */
static void recompute(App *app, int announce) {
    build_all_tables(&app->net, &app->tables);
    if (announce)
        printf("Routing tables recomputed.\n");
}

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
                recompute(app, 0);
            }
            break;
        }
        case 2: {
            char name[NAME_LEN];
            read_string("Router to remove: ", name, NAME_LEN);
            if (remove_router(&app->net, name)) {
                printf("Router %s and all its links removed.\n", name);
                recompute(app, 0);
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
                recompute(app, 0);
            }
            break;
        }
        case 4: {
            char a[NAME_LEN], b[NAME_LEN];
            read_string("First router: ", a, NAME_LEN);
            read_string("Second router: ", b, NAME_LEN);
            if (remove_link(&app->net, a, b)) {
                printf("Link %s <-> %s removed.\n", a, b);
                recompute(app, 0);
            }
            break;
        }
        case 5:
            show_ascii_topology(&app->net);
            display_network(&app->net);
            break;
        case 6:
            load_sample_network(&app->net);
            printf("Sample network loaded.\n");
            recompute(app, 0);
            break;
        case 7:
            if (ask_yes_no("Remove every router and link? 1 = yes, 0 = no: ")) {
                init_network(&app->net);
                recompute(app, 0);
                printf("Network cleared.\n");
            }
            break;
        default:
            break;
        }
    } while (choice != 0);
}

/* ---------------------------------------------------------------- */
/*  2. Routing                                                       */
/* ---------------------------------------------------------------- */

static void menu_routing(App *app) {
    int choice;

    do {
        printf("\n--- Routing ---\n");
        printf("  1. Shortest path between two routers (Dijkstra)\n");
        printf("  2. Best paths from one router to all others\n");
        printf("  3. Check connectivity\n");
        printf("  4. BFS traversal\n");
        printf("  5. DFS traversal\n");
        printf("  6. Routing table of one router\n");
        printf("  7. All routing tables\n");
        printf("  0. Back\n");
        choice = read_int("Choose an option: ", 0, 7);

        switch (choice) {
        case 1: {
            char a[NAME_LEN], b[NAME_LEN];
            read_string("From router: ", a, NAME_LEN);
            read_string("To router: ", b, NAME_LEN);
            show_shortest_path(&app->net, a, b);
            break;
        }
        case 2: {
            char a[NAME_LEN];
            read_string("From router: ", a, NAME_LEN);
            show_all_paths(&app->net, a);
            break;
        }
        case 3:
            show_connectivity(&app->net);
            break;
        case 4: {
            char a[NAME_LEN];
            read_string("Start router: ", a, NAME_LEN);
            show_bfs(&app->net, a);
            break;
        }
        case 5: {
            char a[NAME_LEN];
            read_string("Start router: ", a, NAME_LEN);
            show_dfs(&app->net, a);
            break;
        }
        case 6: {
            char a[NAME_LEN];
            read_string("Router name: ", a, NAME_LEN);
            show_routing_table(&app->net, &app->tables, a);
            break;
        }
        case 7:
            show_all_tables(&app->net, &app->tables);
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
    recompute(&app, 0);

    do {
        printf("\n========== Network Routing Simulator ==========\n");
        printf("  Network: %d routers, %d links\n", app.net.count,
               count_links(&app.net));
        printf("-----------------------------------------------\n");
        printf("  1. Network   (routers, links, topology)\n");
        printf("  2. Routing   (paths, traversal, routing tables)\n");
        printf("  0. Exit\n");
        printf("===============================================\n");
        choice = read_int("Choose an option: ", 0, 2);

        switch (choice) {
        case 1: menu_network(&app);  break;
        case 2: menu_routing(&app);  break;
        case 0: printf("Goodbye!\n"); break;
        default: break;
        }
    } while (choice != 0);

    return 0;
}
