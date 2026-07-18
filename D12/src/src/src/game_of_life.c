/* Conway's game of life ; aA - быстрее, zZ - медленнее, Пробел - завершить */

#include <ncurses.h>
#include <stdio.h>

#define FIELD_HEIGHT 25
#define FIELD_WIDTH 80
#define TOTAL_CELLS (FIELD_HEIGHT * FIELD_WIDTH)

#define DEFAULT_DELAY_MS 300
#define MIN_DELAY_MS 50
#define MAX_DELAY_MS 1000
#define DELAY_STEP_MS 50

typedef struct {
    int cells[FIELD_HEIGHT][FIELD_WIDTH];
} Field;

typedef struct {
    int delay_ms;
    int generation;
    int running;
} GameState;

typedef enum { STATUS_OK = 0, STATUS_INPUT_ERROR, STATUS_TTY_ERROR, STATUS_SCREEN_ERROR } Status;

int main(void);
Status execute_program(Field *first, Field *second);
void print_error(Status status);

Status read_initial_state(Field *field);
Status read_cells(Field *field);
Status validate_trailing_input(void);
static inline int decode_cell(int symbol, int *value);
static inline int is_space_symbol(int symbol);

Status reconnect_input_to_terminal(void);
Status run_game(Field *first, Field *second);
Status initialize_screen(void);
static inline int screen_size_valid(void);
static inline void finish_screen(void);
void game_loop(Field *first, Field *second);
void draw_frame(const Field *field);
void apply_command(int command, GameState *state);
void change_speed(int direction, GameState *state);

void build_next_generation(const Field *current, Field *next);
int count_live_neighbors(const Field *field, int row, int column);
static inline int wrap_coordinate(int coordinate, int limit);
int next_cell_state(int current_state, int neighbors);

/* ===================== High-level control ===================== */

int main(void) {
    Field first = {0};
    Field second = {0};
    Status status = execute_program(&first, &second);
    int exit_code = 0;
    if (status != STATUS_OK) {
        print_error(status);
        exit_code = 1;
    }
    return exit_code;
}

Status execute_program(Field *first, Field *second) {
    Status status = read_initial_state(first);
    if (status == STATUS_OK) {
        status = reconnect_input_to_terminal();
    }
    if (status == STATUS_OK) {
        status = run_game(first, second);
    }
    return status;
}

void print_error(Status status) {
    if (status == STATUS_INPUT_ERROR) {
        fprintf(stderr, "Error: неправильное начальное состояние.\n");
    } else if (status == STATUS_TTY_ERROR) {
        fprintf(stderr, "Error: невозможно считать ввод с клавиатуры.\n");
    } else if (status == STATUS_SCREEN_ERROR) {
        fprintf(stderr, "Error: размер терминала слишком мал или библиотека ncurses не подключена.\n");
    }
}

/* ===================== Initial state input ===================== */

Status read_initial_state(Field *field) {
    Status status = read_cells(field);
    if (status == STATUS_OK) {
        status = validate_trailing_input();
    }
    return status;
}

Status read_cells(Field *field) {
    Status status = STATUS_OK;
    int filled = 0;
    while (status == STATUS_OK && filled < TOTAL_CELLS) {
        int symbol = getchar();
        if (symbol == EOF) {
            status = STATUS_INPUT_ERROR;
        } else if (!is_space_symbol(symbol)) {
            int value = 0;
            if (decode_cell(symbol, &value)) {
                field->cells[filled / FIELD_WIDTH][filled % FIELD_WIDTH] = value;
                ++filled;
            } else {
                status = STATUS_INPUT_ERROR;
            }
        }
    }
    return status;
}

Status validate_trailing_input(void) {
    Status status = STATUS_OK;
    int symbol = getchar();
    while (status == STATUS_OK && symbol != EOF) {
        if (!is_space_symbol(symbol)) {
            status = STATUS_INPUT_ERROR;
        }
        symbol = getchar();
    }
    return status;
}

static inline int decode_cell(int symbol, int *value) {
    int recognized = 1;
    if (symbol == '0') {
        *value = 0;
    } else if (symbol == '1') {
        *value = 1;
    } else {
        recognized = 0;
    }
    return recognized;
}

static inline int is_space_symbol(int symbol) {
    return symbol == ' ' || symbol == '\t' || symbol == '\n' || symbol == '\v' || symbol == '\f' ||
           symbol == '\r';
}

/* ===================== Terminal interface ===================== */

Status reconnect_input_to_terminal(void) {
    Status status = STATUS_OK;
    if (freopen("/dev/tty", "r", stdin) == NULL) {
        status = STATUS_TTY_ERROR;
    }
    return status;
}

Status run_game(Field *first, Field *second) {
    Status status = initialize_screen();
    if (status == STATUS_OK) {
        game_loop(first, second);
        finish_screen();
    }
    return status;
}

Status initialize_screen(void) {
    Status status = STATUS_OK;
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    if (!screen_size_valid()) {
        endwin();
        status = STATUS_SCREEN_ERROR;
    }
    return status;
}

static inline int screen_size_valid(void) { return COLS >= FIELD_WIDTH && LINES >= FIELD_HEIGHT; }

static inline void finish_screen(void) { endwin(); }

void game_loop(Field *first, Field *second) {
    GameState state = {DEFAULT_DELAY_MS, 0, 1};
    Field *current = first;
    Field *next = second;
    while (state.running) {
        draw_frame(current);
        timeout(state.delay_ms);
        int command = getch();
        apply_command(command, &state);
        if (state.running) {
            build_next_generation(current, next);
            Field *temp = current;
            current = next;
            next = temp;
            state.generation += 1;
        }
    }
}

void draw_frame(const Field *field) {
    erase();
    for (int row = 0; row < FIELD_HEIGHT; ++row) {
        for (int column = 0; column < FIELD_WIDTH; ++column) {
            char glyph = field->cells[row][column] ? '*' : ' ';
            mvaddch(row, column, glyph);
        }
    }
    refresh();
}

void apply_command(int command, GameState *state) {
    if (command == 'a' || command == 'A') {
        change_speed(-1, state);
    } else if (command == 'z' || command == 'Z') {
        change_speed(1, state);
    } else if (command == ' ') {
        state->running = 0;
    }
}

void change_speed(int direction, GameState *state) {
    if (direction < 0) {
        if (state->delay_ms - DELAY_STEP_MS >= MIN_DELAY_MS) {
            state->delay_ms -= DELAY_STEP_MS;
        }
    } else {
        if (state->delay_ms + DELAY_STEP_MS <= MAX_DELAY_MS) {
            state->delay_ms += DELAY_STEP_MS;
        }
    }
}

/* ===================== Game logic ===================== */

void build_next_generation(const Field *current, Field *next) {
    for (int row = 0; row < FIELD_HEIGHT; ++row) {
        for (int column = 0; column < FIELD_WIDTH; ++column) {
            int neighbors = count_live_neighbors(current, row, column);
            next->cells[row][column] = next_cell_state(current->cells[row][column], neighbors);
        }
    }
}

int count_live_neighbors(const Field *field, int row, int column) {
    int live = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dy != 0 || dx != 0) {
                int r = wrap_coordinate(row + dy, FIELD_HEIGHT);
                int c = wrap_coordinate(column + dx, FIELD_WIDTH);
                live += field->cells[r][c];
            }
        }
    }
    return live;
}

static inline int wrap_coordinate(int coordinate, int limit) { return (coordinate + limit) % limit; }

int next_cell_state(int current_state, int neighbors) {
    int next = 0;
    if (current_state) {
        next = (neighbors == 2 || neighbors == 3);
    } else {
        next = (neighbors == 3);
    }
    return next;
}
