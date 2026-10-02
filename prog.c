#include <ctype.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

enum { Width = 64, Height = 40 };
enum Material { Air, Rock, Sand };

struct Cell {
    unsigned char material;
};

static struct Cell world[Height][Width];
static unsigned char updated[Height][Width];
static uint32_t seed = 91;
static struct termios saved;
static volatile sig_atomic_t done;

static const unsigned char colors[] = {235, 241, 179};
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
    (void)moving;
    return target == Air;
}

static int move_to(int x, int y, int nx, int ny)
{
    struct Cell current = world[y][x];
    enum Material target = world[ny][nx].material;
    if (!can_enter(current.material, target) || (target != Air && updated[ny][nx]))
        return 0;
    world[y][x] = world[ny][nx];
    world[ny][nx] = current;
    updated[y][x] = updated[ny][nx] = 1;
    return 1;
}

static void advance_cell(int x, int y)
{
    enum Material material = world[y][x].material;
    if (material != Sand)
        return;

    int side = random_bits() & 1 ? 1 : -1;
    if (move_to(x, y, x, y + 1) ||
        move_to(x, y, x + side, y + 1) ||
        move_to(x, y, x - side, y + 1))
        return;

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

static void display(void)
{
    for (int y = 0; y < Height; y += 2) {
        for (int x = 0; x < Width; ++x) {
            unsigned upper = colors[world[y][x].material];
            unsigned lower = colors[world[y + 1][x].material];
            printf("\33[38;5;%u;48;5;%um\342\226\200", upper, lower);

        }
        printf("\33[0m\33[K\r\n");
    }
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


    unsigned char input;
    clear_world();
    printf("\33[?1049h\33[?25l\33[2J");
    while (!done) {
        while (read(STDIN_FILENO, &input, 1) == 1) {
            int key = tolower(input);
            if (key == 'q') { done = 1; break; }
        }
        if (done)
            break;
        if (random_bits() % 3 == 0)
            world[1][Width / 2].material = Sand;
        display();
        tick();

        poll(0, 0, 30);
    }
    printf("\33[0m\33[?25h\33[?1049l");
    tcsetattr(STDIN_FILENO, TCSANOW, &saved);
    return 0;
}
