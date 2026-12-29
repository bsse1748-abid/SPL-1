#include <stdio.h>
#include "failure.h"
#include "dijkstra.h"

/* ---------- routers ---------- */

int fail_router(Network *net, const char *name) {
    int r = find_router(net, name);
    if (r == -1) {
        printf("Error: router '%s' not found.\n", name);
        return 0;
    }
    if (net->routers[r].status == STATUS_DOWN) {
        printf("Router %s is already DOWN.\n", name);
        return 0;
    }
    net->routers[r].status = STATUS_DOWN;
    return 1;
}

int restore_router(Network *net, const char *name) {
    int r = find_router(net, name);
    if (r == -1) {
        printf("Error: router '%s' not found.\n", name);
        return 0;
    }
    if (net->routers[r].status == STATUS_UP) {
        printf("Router %s is already UP.\n", name);
        return 0;
    }
    net->routers[r].status = STATUS_UP;
    return 1;
}

/* ---------- links ---------- */

/* Shared checks: both routers exist, and a link exists between them. */
static int find_link(const Network *net, const char *nameA, const char *nameB,
                     int *a, int *b) {
    *a = find_router(net, nameA);
    *b = find_router(net, nameB);

    if (*a == -1) { printf("Error: router '%s' not found.\n", nameA); return 0; }
    if (*b == -1) { printf("Error: router '%s' not found.\n", nameB); return 0; }
    if (net->cost[*a][*b] == NO_LINK) {
        printf("Error: there is no link between %s and %s.\n", nameA, nameB);
        return 0;
    }
    return 1;
}

int fail_link(Network *net, const char *nameA, const char *nameB) {
    int a, b;
    if (!find_link(net, nameA, nameB, &a, &b))
        return 0;
    if (net->link_up[a][b] == 0) {
        printf("Link %s <-> %s is already DOWN.\n", nameA, nameB);
        return 0;
    }
    net->link_up[a][b] = net->link_up[b][a] = 0;     /* cost is kept */
    return 1;
}

int restore_link(Network *net, const char *nameA, const char *nameB) {
    int a, b;
    if (!find_link(net, nameA, nameB, &a, &b))
        return 0;
    if (net->link_up[a][b] == 1) {
        printf("Link %s <-> %s is already UP.\n", nameA, nameB);
        return 0;
    }
    net->link_up[a][b] = net->link_up[b][a] = 1;
    return 1;
}

/* ---------- reporting ---------- */

int count_failures(const Network *net) {
    int failures = 0;

    for (int i = 0; i < net->count; i++) {
        if (net->routers[i].status == STATUS_DOWN)
            failures++;
    }
    for (int i = 0; i < net->count; i++) {
        for (int j = i + 1; j < net->count; j++) {
            if (net->cost[i][j] != NO_LINK && net->link_up[i][j] == 0)
                failures++;
        }
    }
    return failures;
}

void show_failures(const Network *net) {
    int found = 0;

    printf("\n=== Current failures ===\n");

    for (int i = 0; i < net->count; i++) {
        if (net->routers[i].status == STATUS_DOWN) {
            printf("  Router DOWN: %s\n", net->routers[i].name);
            found = 1;
        }
    }
    for (int i = 0; i < net->count; i++) {
        for (int j = i + 1; j < net->count; j++) {
            if (net->cost[i][j] != NO_LINK && net->link_up[i][j] == 0) {
                printf("  Link DOWN:   %s <-> %s (cost %d)\n",
                       net->routers[i].name, net->routers[j].name, net->cost[i][j]);
                found = 1;
            }
        }
    }
    if (!found)
        printf("  None. All routers and links are UP.\n");
    printf("\n");
}

void compare_route_with_link_failure(Network *net, const char *from, const char *to,
                                     const char *nameA, const char *nameB) {
    if (find_router(net, from) == -1) {
        printf("Error: router '%s' not found.\n", from);
        return;
    }
    if (find_router(net, to) == -1) {
        printf("Error: router '%s' not found.\n", to);
        return;
    }

    printf("\nBefore failure:\n");
    show_shortest_path(net, from, to);

    if (!fail_link(net, nameA, nameB))
        return;                                       /* error already printed */

    printf("\nAfter link %s <-> %s fails:\n", nameA, nameB);
    show_shortest_path(net, from, to);
}
