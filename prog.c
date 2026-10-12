#include <ctype.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

enum { Width = 64, Height = 40 };
enum Material { Air, Rock, Sand, Water };

struct Cell {
    unsigned char material;
};

struct Point {
    int x, y;
};

static struct Cell world[Height][Width];
static unsigned char updated[Height][Width];
static uint32_t seed = 91;
static struct termios saved;
static volatile sig_atomic_t done;

static const unsigned char colors[] = {235, 241, 179, 39};
static const struct {
    enum Material material;
    const char *name;
} brushes[] = {
    {Sand, "Sand"}, {Water, "Water"}, {Rock, "Rock"}, {Air, "Eraser"}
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
            world[y][x] = (struct Cell){rim ? Rock : Air};
        }
    }
}

static int can_enter(enum Material moving, enum Material target)
{
    return target == Air || (moving == Sand && target == Water);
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

static void advance_cell(int x, int y)
{
    enum Material material = world[y][x].material;
    if (material != Sand && material != Water)
        return;

    int side = random_bits() & 1 ? 1 : -1;
    if (move_to(x, y, x, y + 1) ||
        move_to(x, y, x + side, y + 1) ||
        move_to(x, y, x - side, y + 1))
        return;
    if (material == Water && !move_to(x, y, x + side, y))
        move_to(x, y, x - side, y);
}

static void tick(void)
{
    memset(updated, 0, sizeof updated);
    for (int y = Height - 2; y > 0; --y) {
        int right_first = random_bits() & 1;
        for (int column = 1; column < Width - 1; ++column) {
            int x = right_first ? Width - 1 - column : column;
            if (!updated[y][x])
                advance_cell(x, y);
        }
    }
}

static void paint(struct Point cursor, unsigned tool)
{
    world[cursor.y][cursor.x] = (struct Cell){brushes[tool].material};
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
    printf("1 Sand  2 Water  3 Rock  4 Eraser\33[K\r\n");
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
            if (key >= '1' && key <= '4') tool = key - '1';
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
