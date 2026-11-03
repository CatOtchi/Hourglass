#include <ctype.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

enum { Width = 64, Height = 40, Area = Width * Height };
enum Material { Air, Rock, Sand, Water, Lava, Steam, Glass, Moss };
enum { SteamCoolingTime = 85 };

struct Cell {
    unsigned char material;
    unsigned char life;
};

struct Point {
    int x, y;
};

static struct Cell world[Height][Width];
static unsigned char updated[Height][Width];
static uint32_t seed = 91;
static struct termios saved;
static volatile sig_atomic_t done;

static const struct Point faces[] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
static const unsigned char colors[] = {235, 241, 179, 39, 202, 153, 98, 77};
static const struct {
    enum Material material;
    const char *name;
} brushes[] = {
    {Sand, "Sand"}, {Water, "Water"}, {Lava, "Lava"},
    {Rock, "Rock"}, {Moss, "Moss"}, {Air, "Eraser"}
};

static uint32_t random_bits(void)
{
    seed = seed * UINT32_C(1664525) + UINT32_C(1013904223);
    return seed >> 16;
}

static void finish(int sig)
{
    (void)sig;
    done = 1;
}

static void clear_world(void)
{
    for (int y = 0; y < Height; ++y) {
        for (int x = 0; x < Width; ++x) {
            int rim = x == 0 || x == Width - 1 || y == 0 || y == Height - 1;
            world[y][x] = (struct Cell){rim ? Rock : Air, 0};
        }
    }
}

static struct Cell vapor(void)
{
    return (struct Cell){Steam, SteamCoolingTime + random_bits() % 35};
}

static const struct Reaction {
    enum Material first, second;
    enum Material result_a, result_b;
    unsigned odds;
} reactions[] = {
    {Water, Lava, Steam, Glass, 1},
    {Sand, Lava, Glass, Lava, 1},
    {Lava, Moss, Lava, Steam, 1},
    {Water, Moss, Moss, Moss, 12}
};

static int react(struct Cell *a, struct Cell *b)
{
    if (a->material > b->material) {
        struct Cell *swap = a;
        a = b;
        b = swap;
    }
    for (unsigned i = 0; i < sizeof reactions / sizeof reactions[0]; ++i) {
        const struct Reaction *rule = &reactions[i];
        if (a->material != rule->first || b->material != rule->second)
            continue;
        if (rule->odds > 1 && random_bits() % rule->odds)
            return 0;
        if (a->material != rule->result_a)
            *a = rule->result_a == Steam ? vapor() : (struct Cell){rule->result_a, 0};
        if (b->material != rule->result_b)
            *b = rule->result_b == Steam ? vapor() : (struct Cell){rule->result_b, 0};
        return 1;
    }
    return 0;
}

static void contacts(void)
{
    /* Shared faces are contact. Two cells on opposite sides of a step are separate. */
    for (int y = 1; y < Height - 1; ++y) {
        for (int x = 1; x < Width - 1; ++x) {
            for (int face = 0; face < 2 && !updated[y][x]; ++face) {
                int nx = x + faces[face].x, ny = y + faces[face].y;
                if (!updated[ny][nx] && react(&world[y][x], &world[ny][nx]))
                    updated[y][x] = updated[ny][nx] = 1;
            }
        }
    }
}

static int can_enter(enum Material moving, enum Material target)
{
    return target == Air || (moving != Steam && target == Steam) ||
        (moving == Sand && target == Water);
}

static int move_to(int x, int y, int nx, int ny)
{
    struct Cell current = world[y][x];
    enum Material target = world[ny][nx].material;
    if (!can_enter(current.material, target) || (target != Air && updated[ny][nx]))
        return 0;
    if (x != nx && y != ny &&
        !can_enter(current.material, world[y][nx].material) &&
        !can_enter(current.material, world[ny][x].material))
        return 0;

    world[y][x] = world[ny][nx];
    world[ny][nx] = current;
    updated[y][x] = updated[ny][nx] = 1;
    return 1;
}

static int distance_to_drop(int x, int y, int direction, int reach, enum Material liquid)
{
    for (int distance = 1; distance <= reach; ++distance) {
        int next = x + direction * distance;
        if (!can_enter(liquid, world[y][next].material))
            break;
        if (can_enter(liquid, world[y + 1][next].material))
            return distance;
    }
    return reach + 1;
}

static void spread_liquid(int x, int y, int direction, enum Material liquid)
{
    int reach = liquid == Water ? 7 : 2;
    int first = distance_to_drop(x, y, direction, reach, liquid);
    int other = distance_to_drop(x, y, -direction, reach, liquid);
    if (other < first) {
        direction = -direction;
        first = other;
    }
    if (first <= reach || world[y - 1][x].material == liquid ||
        (liquid == Water && random_bits() % 16 == 0)) {
        if (!move_to(x, y, x + direction, y))
            move_to(x, y, x - direction, y);
    }
}

static int steam_condenses(int x, int y)
{
    struct Cell *steam = &world[y][x];
    for (int face = 0; face < 4; ++face) {
        int nx = x + faces[face].x, ny = y + faces[face].y;
        if (world[ny][nx].material == Lava) {
            if (steam->life < SteamCoolingTime)
                steam->life = SteamCoolingTime;
            return 0;
        }
    }
    return !steam->life || --steam->life == 0;
}

static void advance_cell(int x, int y)
{
    struct Cell *cell = &world[y][x];
    enum Material material = cell->material;
    if (material != Sand && material != Water && material != Lava && material != Steam)
        return;
    if (material == Lava && random_bits() % 3)
        return;
    if (material == Steam && steam_condenses(x, y)) {
        *cell = (struct Cell){Water, 0};
        return;
    }

    int fall = material == Steam ? -1 : 1;
    int side = random_bits() & 1 ? 1 : -1;
    if (move_to(x, y, x, y + fall) ||
        move_to(x, y, x + side, y + fall) ||
        move_to(x, y, x - side, y + fall))
        return;

    if (material == Water || material == Lava) {
        spread_liquid(x, y, side, material);
    } else if (material == Steam && !move_to(x, y, x + side, y)) {
        move_to(x, y, x - side, y);
    }
}

static void level_water(void)
{
    unsigned char seen[Height][Width] = {{0}};
    struct Point queue[Area];
    for (int y = 1; y < Height - 1; ++y) {
        for (int x = 1; x < Width - 1; ++x) {
            if (seen[y][x] || world[y][x].material != Water)
                continue;
            int head = 0, tail = 1;
            struct Point high = {0, Height};
            struct Point low = {0, 0};
            queue[0] = (struct Point){x, y};
            seen[y][x] = 1;
            while (head < tail) {
                struct Point cell = queue[head++];
                if (world[cell.y - 1][cell.x].material == Air) {
                    if (cell.y < high.y)
                        high = cell;
                    if (cell.y - 1 > low.y)
                        low = (struct Point){cell.x, cell.y - 1};
                }
                for (int face = 0; face < 4; ++face) {
                    int nx = cell.x + faces[face].x, ny = cell.y + faces[face].y;
                    if (!seen[ny][nx] && world[ny][nx].material == Water) {
                        seen[ny][nx] = 1;
                        queue[tail++] = (struct Point){nx, ny};
                    }
                }
            }
            /* Transfer one cell of water through the connected pool to the lower surface. */
            if (high.y < low.y) {
                world[high.y][high.x] = (struct Cell){Air, 0};
                world[low.y][low.x] = (struct Cell){Water, 0};
                seen[low.y][low.x] = 1;
            }
        }
    }
}

static void tick(void)
{
    memset(updated, 0, sizeof updated);
    contacts();
    for (int y = Height - 2; y > 0; --y) {
        int right_first = random_bits() & 1;
        for (int column = 1; column < Width - 1; ++column) {
            int x = right_first ? Width - 1 - column : column;
            if (!updated[y][x])
                advance_cell(x, y);
        }
    }
    level_water();
}

static void paint(struct Point cursor, unsigned tool)
{
    world[cursor.y][cursor.x] = (struct Cell){brushes[tool].material, 0};
}

static int clamp(int value, int high)
{
    return value < 1 ? 1 : value > high ? high : value;
}

static void display(struct Point cursor, unsigned tool, int drawing, int paused)
{
    /* The thin marks and half blocks point to the upper or lower simulation cell. */
    static const char *const cursor_marks[2][2] = {
        {"\342\226\224", "\342\226\201"},
        {"\342\226\200", "\342\226\204"}
    };
    printf("\33[H  \33[48;5;%dm  \33[0m  %u %s\33[K\r\n",
           colors[brushes[tool].material], tool + 1, brushes[tool].name);
    for (int y = 0; y < Height; y += 2) {
        for (int x = 0; x < Width; ++x) {
            unsigned upper = colors[world[y][x].material];
            unsigned lower = colors[world[y + 1][x].material];
            if (x == cursor.x && cursor.y / 2 == y / 2) {
                int bottom = cursor.y != y;
                printf("\33[38;5;255;48;5;%um%s", bottom ? upper : lower,
                       cursor_marks[drawing][bottom]);
            } else {
                printf("\33[38;5;%u;48;5;%um\342\226\200", upper, lower);
            }
        }
        printf("\33[0m\33[K\r\n");
    }
    printf("1 Sand  2 Water  3 Lava  4 Rock  5 Moss  6 Eraser\33[K\r\n");
    printf("WASD move  Space brush  P %s  C clear  Q quit\33[K\r\n",
           paused ? "resume" : "pause");
    fflush(stdout);
}

int main(void)
{
    struct termios mode;
    if (tcgetattr(STDIN_FILENO, &saved))
        return 1;
    mode = saved;
    mode.c_lflag &= ~(ICANON | ECHO);
    mode.c_cc[VMIN] = mode.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &mode))
        return 1;
    signal(SIGINT, finish);
    signal(SIGTERM, finish);

    struct Point cursor = {32, 10};
    unsigned tool = 0;
    int drawing = 0, paused = 0;
    unsigned char input;
    clear_world();
    printf("\33[?1049h\33[?25l\33[2J");
    while (!done) {
        while (read(STDIN_FILENO, &input, 1) == 1) {
            int key = tolower(input);
            if (key == 'q') { done = 1; break; }
            if (key >= '1' && key <= '6') tool = key - '1';
            if (key == ' ') drawing ^= 1;
            if (key == 'p') paused ^= 1;
            if (key == 'c') clear_world();
            cursor.x = clamp(cursor.x + (key == 'd') - (key == 'a'), Width - 2);
            cursor.y = clamp(cursor.y + (key == 's') - (key == 'w'), Height - 2);
            if (drawing)
                paint(cursor, tool);
        }
        if (done)
            break;
        if (drawing)
            paint(cursor, tool);
        display(cursor, tool, drawing, paused);
        if (!paused)
            tick();
        poll(0, 0, 30);
    }
    printf("\33[0m\33[?25h\33[?1049l");
    tcsetattr(STDIN_FILENO, TCSANOW, &saved);
    return 0;
}
