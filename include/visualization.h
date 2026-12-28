#ifndef VISUALIZATION_H
#define VISUALIZATION_H

#include "graph.h"

/* Show the sample R1-R5 as ASCII art; otherwise show a dynamic adjacency view. */
void show_ascii_topology(const Network *net);

/* ---------- packet animation ---------- */

/* What the screen should say about the packet in the current frame. */
typedef struct {
    int packet_id;
    int source;
    int destination;
    int ttl;
    int hops;
    int total_cost;
    const char *message;         /* one line of narration, may be NULL */
} PacketView;

/*
 * Start an animation. Chooses the view:
 *   - the R1-R5 diagram (redrawn in place) if the terminal supports ANSI
 *     and the network is the sample shape,
 *   - otherwise a simple one-line "strip" that works on any terminal.
 */
void anim_start(const Network *net);

/* The packet is resting at a router (shown as <R3> in the diagram). */
void anim_show(const Network *net, const PacketView *view, int at_router);

/* The packet travels along the link from -> to, one frame per step. */
void anim_move(const Network *net, const PacketView *view,
               int from, int to, int delay_ms);

#endif
