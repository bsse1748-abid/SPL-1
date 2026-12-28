#include <stdio.h>
#include <string.h>
#include "visualization.h"
#include "terminal.h"

#define SAMPLE_ROWS 6
#define SAMPLE_COLS 40
#define FRAME_LINES 10          /* diagram (6) + blank + legend + status + message */
#define STRIP_WIDTH 24

typedef char Grid[SAMPLE_ROWS][SAMPLE_COLS + 1];

/* ================= sample-network detection (unchanged) ================= */

/* Return 1 only when this graph has exactly the six sample links. */
static int is_sample_shape(const Network *net, int id[5]) {
    static const int links[6][2] = {
        {0, 1}, {1, 2}, {0, 2}, {0, 3}, {2, 4}, {3, 4}
    };
    int edge_count = 0;

    if (net->count != 5)
        return 0;

    for (int i = 0; i < 5; i++) {
        char name[NAME_LEN];
        snprintf(name, sizeof(name), "R%d", i + 1);
        id[i] = find_router(net, name);
        if (id[i] == -1)
            return 0;
    }

    for (int i = 0; i < net->count; i++) {
        for (int j = i + 1; j < net->count; j++) {
            if (net->cost[i][j] != NO_LINK)
                edge_count++;
        }
    }

    if (edge_count != 6)
        return 0;

    for (int i = 0; i < 6; i++) {
        int a = id[links[i][0]];
        int b = id[links[i][1]];
        if (net->cost[a][b] == NO_LINK)
            return 0;
    }
    return 1;
}

/* 'X' marks a physically present but currently unusable link. */
static void edge_label(const Network *net, int a, int b, char label[16]) {
    if (edge_usable(net, a, b))
        snprintf(label, 16, "%d", net->cost[a][b]);
    else
        snprintf(label, 16, "X");
}

/* ================= the diagram as a character grid ================= */

/* sample index 0..4 = R1..R5 -> {row, left bracket column, right bracket column} */
static const int ROUTER_POS[5][3] = {
    {5, 7, 10},     /* R1 */
    {0, 0, 3},      /* R2 */
    {0, 14, 17},    /* R3 */
    {5, 28, 31},    /* R4 */
    {0, 28, 31}     /* R5 */
};

static void put_row(Grid grid, int row, const char *text) {
    size_t n = strlen(text);
    if (n > SAMPLE_COLS)
        n = SAMPLE_COLS;
    memcpy(grid[row], text, n);
}

static void mark_router(Grid grid, int sample_idx, char open, char close) {
    grid[ROUTER_POS[sample_idx][0]][ROUTER_POS[sample_idx][1]] = open;
    grid[ROUTER_POS[sample_idx][0]][ROUTER_POS[sample_idx][2]] = close;
}

/*
 * Draw the sample network. Every line touches the router it belongs to.
 * Link labels show the cost, or X when the link cannot be used.
 * A DOWN router is drawn as xR3x.
 */
static void build_sample_grid(const Network *net, const int r[5], Grid grid) {
    char c12[16], c23[16], c13[16], c14[16], c35[16], c45[16];
    char line[128];

    edge_label(net, r[0], r[1], c12);
    edge_label(net, r[1], r[2], c23);
    edge_label(net, r[0], r[2], c13);
    edge_label(net, r[0], r[3], c14);
    edge_label(net, r[2], r[4], c35);
    edge_label(net, r[3], r[4], c45);

    for (int i = 0; i < SAMPLE_ROWS; i++) {
        memset(grid[i], ' ', SAMPLE_COLS);
        grid[i][SAMPLE_COLS] = '\0';
    }

    snprintf(line, sizeof(line), "[R2]---%-4s---[R3]---%-4s---[R5]", c23, c35);
    put_row(grid, 0, line);
    put_row(grid, 1, "   \\          /              |");
    snprintf(line, sizeof(line), "%-4s\\        /%-4s           | %-4s", c12, c13, c45);
    put_row(grid, 2, line);
    put_row(grid, 3, "     \\      /                |");
    put_row(grid, 4, "      \\    /                 |");
    snprintf(line, sizeof(line), "       [R1]------%-4s-------[R4]", c14);
    put_row(grid, 5, line);

    for (int i = 0; i < 5; i++) {
        if (net->routers[r[i]].status == STATUS_DOWN)
            mark_router(grid, i, 'x', 'x');
    }
}

/* ================= static topology views ================= */

static void show_sample_topology(const Network *net, const int r[5]) {
    Grid grid;
    build_sample_grid(net, r, grid);

    printf("\n=== ASCII TOPOLOGY (R1-R5) ===\n");
    for (int i = 0; i < SAMPLE_ROWS; i++)
        printf("%s\n", grid[i]);

    printf("\nNumbers are link costs. X = unusable (failed link or DOWN router).\n");
    printf("xR3x = router is DOWN.\n");
    printf("Router status: ");
    for (int i = 0; i < 5; i++) {
        printf("%s:%s%s", net->routers[r[i]].name,
               net->routers[r[i]].status == STATUS_UP ? "UP" : "DOWN",
               i == 4 ? "\n" : "  ");
    }
}

/* Always truthful for any user-created graph, no coordinates needed. */
static void show_adjacency_view(const Network *net) {
    printf("\n=== NETWORK TOPOLOGY (ADJACENCY VIEW) ===\n");
    for (int i = 0; i < net->count; i++) {
        int links = 0;
        printf("  %s [%s] -> ", net->routers[i].name,
               net->routers[i].status == STATUS_UP ? "UP" : "DOWN");

        for (int j = 0; j < net->count; j++) {
            if (net->cost[i][j] == NO_LINK)
                continue;

            if (links++)
                printf(", ");

            printf("%s(cost=%d,%s)", net->routers[j].name,
                   net->cost[i][j],
                   edge_usable(net, i, j) ? "UP" : "UNUSABLE");
        }
        if (links == 0)
            printf("(no links)");
        printf("\n");
    }
}

void show_ascii_topology(const Network *net) {
    if (net->count == 0) {
        printf("\nNetwork is empty. Add routers or load the sample first.\n");
        return;
    }

    int r[5];
    if (is_sample_shape(net, r))
        show_sample_topology(net, r);
    else
        show_adjacency_view(net);
}

/* ================= packet animation ================= */

/*
 * For every link: the screen cells the '*' marker visits, listed from
 * router "from" to router "to" (sample indices: 0 = R1 ... 4 = R5).
 * Travelling the other way just walks the list backwards.
 */
typedef struct {
    int from, to;
    int n;
    int cells[8][2];            /* {row, column} */
} SampleLink;

static const SampleLink SAMPLE_LINKS[6] = {
    {1, 2, 6, {{0, 4},  {0, 5},  {0, 6},  {0, 11}, {0, 12}, {0, 13}}},          /* R2-R3 */
    {2, 4, 6, {{0, 18}, {0, 19}, {0, 20}, {0, 25}, {0, 26}, {0, 27}}},          /* R3-R5 */
    {1, 0, 4, {{1, 3},  {2, 4},  {3, 5},  {4, 6}}},                             /* R2-R1 */
    {2, 0, 4, {{1, 14}, {2, 13}, {3, 12}, {4, 11}}},                            /* R3-R1 */
    {4, 3, 4, {{1, 29}, {2, 29}, {3, 29}, {4, 29}}},                            /* R5-R4 */
    {0, 3, 7, {{5, 11}, {5, 13}, {5, 15}, {5, 21}, {5, 23}, {5, 25}, {5, 27}}}  /* R1-R4 */
};

/* state of the animation that is running */
static int g_diagram = 0;       /* 1 = diagram view, 0 = strip view */
static int g_ids[5];            /* router id of R1..R5 */
static int g_lines_drawn = 0;   /* lines the previous frame occupies */

static int sample_index(int router_id) {
    for (int i = 0; i < 5; i++) {
        if (g_ids[i] == router_id)
            return i;
    }
    return -1;
}

static const SampleLink *find_sample_link(int a, int b, int *reverse) {
    for (int i = 0; i < 6; i++) {
        if (SAMPLE_LINKS[i].from == a && SAMPLE_LINKS[i].to == b) {
            *reverse = 0;
            return &SAMPLE_LINKS[i];
        }
        if (SAMPLE_LINKS[i].from == b && SAMPLE_LINKS[i].to == a) {
            *reverse = 1;
            return &SAMPLE_LINKS[i];
        }
    }
    return NULL;
}

/* Redraw the whole frame in place: move up, then overwrite every line. */
static void draw_frame(const Network *net, const PacketView *v, Grid grid) {
    if (g_lines_drawn > 0)
        printf("\033[%dA", g_lines_drawn);

    for (int i = 0; i < SAMPLE_ROWS; i++)
        printf("  %s\033[K\n", grid[i]);
    printf("\033[K\n");
    printf("  *=packet  <R3>=packet is here  xR3x=router DOWN  X=link failed\033[K\n");
    printf("  Packet #%d   %s -> %s   hop %d   TTL %d   cost %d\033[K\n",
           v->packet_id, net->routers[v->source].name,
           net->routers[v->destination].name, v->hops, v->ttl, v->total_cost);
    printf("  >> %s\033[K\n", v->message ? v->message : "");
    fflush(stdout);
    g_lines_drawn = FRAME_LINES;
}

void anim_start(const Network *net) {
    g_lines_drawn = 0;
    g_diagram = term_ansi() && is_sample_shape(net, g_ids);

    if (!g_diagram && term_ansi())
        printf("(The diagram animation is available for the R1-R5 sample network; "
               "showing a simple view.)\n");
}

void anim_show(const Network *net, const PacketView *v, int at_router) {
    if (g_diagram) {
        Grid grid;
        build_sample_grid(net, g_ids, grid);
        int idx = sample_index(at_router);
        if (idx != -1 && net->routers[at_router].status == STATUS_UP)
            mark_router(grid, idx, '<', '>');
        draw_frame(net, v, grid);
    } else {
        printf("  [%s] %s\n", net->routers[at_router].name,
               v->message ? v->message : "");
        printf("       hop %d | TTL %d | cost %d\n", v->hops, v->ttl, v->total_cost);
    }
}

void anim_move(const Network *net, const PacketView *v,
               int from, int to, int delay_ms) {
    int reverse = 0;
    const SampleLink *link = NULL;

    if (g_diagram)
        link = find_sample_link(sample_index(from), sample_index(to), &reverse);

    if (link != NULL) {
        for (int k = 0; k < link->n; k++) {
            int idx = reverse ? link->n - 1 - k : k;
            Grid grid;
            build_sample_grid(net, g_ids, grid);
            grid[link->cells[idx][0]][link->cells[idx][1]] = '*';
            draw_frame(net, v, grid);
            term_sleep_ms(delay_ms);
        }
        return;
    }

    /* strip view: one line redrawn with '\r', works on every terminal */
    for (int i = 0; i < STRIP_WIDTH; i++) {
        printf("\r  %-6s [", net->routers[from].name);
        for (int k = 0; k < STRIP_WIDTH; k++)
            putchar(k == i ? '*' : '-');
        printf("] %-6s (link cost %d)  ", net->routers[to].name, net->cost[from][to]);
        fflush(stdout);
        term_sleep_ms(delay_ms / 4);
    }
    printf("\n");
}
