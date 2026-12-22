#ifndef ROUTING_TABLE_H
#define ROUTING_TABLE_H

#include "graph.h"

/* One row of a routing table: "to reach this destination, send to next_hop". */
typedef struct {
    int next_hop;      /* -1 if the destination is the router itself or unreachable */
    int cost;          /* total path cost, INF if unreachable */
} RoutingEntry;

/* table[r][d] = the row router r uses for destination d */
typedef struct {
    RoutingEntry table[MAX_ROUTERS][MAX_ROUTERS];
    int count;         /* number of routers when the tables were built */
} RoutingTables;

/* Run Dijkstra from every router and fill all tables.
 * Call again after any change to the network. */
void build_all_tables(const Network *net, RoutingTables *rt);

/* Print the routing table of one router (by name) / of all routers. */
void show_routing_table(const Network *net, const RoutingTables *rt, const char *name);
void show_all_tables(const Network *net, const RoutingTables *rt);

#endif
