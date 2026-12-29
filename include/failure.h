#ifndef FAILURE_H
#define FAILURE_H

#include "graph.h"

/*
 * Fail / restore a router or a link. A failed element keeps its data
 * (name, cost) so it can be restored later; only its status changes.
 * Each function returns 1 on success and 0 on error (message is printed).
 * After a successful call the caller should rebuild the routing tables.
 */
int fail_router(Network *net, const char *name);
int restore_router(Network *net, const char *name);
int fail_link(Network *net, const char *nameA, const char *nameB);
int restore_link(Network *net, const char *nameA, const char *nameB);

/* Number of routers that are DOWN plus links that are DOWN. */
int count_failures(const Network *net);

/* Print every router and link that is currently DOWN. */
void show_failures(const Network *net);

/*
 * Demo helper: print the best route from -> to, fail the link a <-> b,
 * then print the best route again so the effect of the failure is visible.
 * The link stays failed afterwards (use restore_link to bring it back).
 */
void compare_route_with_link_failure(Network *net, const char *from, const char *to,
                                     const char *nameA, const char *nameB);

#endif
