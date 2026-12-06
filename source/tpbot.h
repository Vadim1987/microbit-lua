// -*- mode: c; indent-tabs-mode: nil; -*-
#ifndef TPBOT_H
#define TPBOT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "lua.h"

// The tpbot module, as X(Lua name, C function): the TPBot Classic's
// commands, each sending one Classic frame and returning, and its line
// sensors.
#define TPBOT_FUNCTIONS                                 \
    X(set_car_light,    tpbot_set_car_light)            \
    X(set_motors_speed, tpbot_set_motors_speed)         \
    X(set_servo,        tpbot_set_servo)		\
    X(info,             tpbot_info)                     \
    X(get_distance,     tpbot_get_distance)             \
    X(echo,             tpbot_echo)                     \
    X(getLine,          tpbot_get_line)                 \
    X(watchLine,        tpbot_watch_line)

// The tpbot2 module: the TPBot Edu's commands, each sending one Edu frame
// and returning, whether its last move still runs, and its line sensors.
#define TPBOT2_FUNCTIONS                                \
    X(set_car_light,    tpbot2_set_car_light)           \
    X(set_motors_speed, tpbot2_set_motors_speed)        \
    X(speed_control,    tpbot2_speed_control)           \
    X(set_speed,        tpbot2_set_speed)               \
    X(run_distance,     tpbot2_run_distance)            \
    X(turn,             tpbot2_turn)                    \
    X(pivot,            tpbot2_pivot)                   \
    X(busy,             tpbot2_busy)                    \
    X(set_servo,        tpbot2_set_servo)               \
    X(adjust_motor_speed, tpbot2_adjust_motor_speed)    \
    X(reset_motor_adjust, tpbot2_reset_motor_adjust)    \
    X(info,             tpbot_info)                     \
    X(get_distance,     tpbot_get_distance)             \
    X(echo,             tpbot_echo)                     \
    X(getLine,          tpbot_get_line)                 \
    X(watchLine,        tpbot2_watch_line)

#define X(name, function) int function(lua_State *L);
TPBOT_FUNCTIONS
TPBOT2_FUNCTIONS
#undef X


// What a robot command says when no robot answers on the bus: tpbot's,
// tpbot2's and Nezha 2's
extern const char robot_no_answer[];

// What the commands need of the board, given by the firmware, or by the
// host test in its place.

// Write length bytes to the device at address on the I2C bus: 0 when it
// took them, anything else when it did not. data may be anywhere, a string
// literal in flash included.
int tpbot_i2c_write(int address, const char *data, size_t length);

// Read length bytes from the device at address: 0 when it gave them,
// anything else when it did not. A TPBot Classic that is read from holds
// the bus until it is switched off and on.
int tpbot_i2c_read(int address, char *data, size_t length);

// The sonar's echo in microseconds, or -1 when none came.
int tpbot_echo_us(void);

// The longest a sonar's echo lasts, with nothing in front of it.
#define ECHO_LONGEST_US 60000

// The line sensors under the robot, 1 for a line under the left one, 2
// under the right, 3 under both.
int tpbot_line(void);

// With on, from now on raise an event at each edge of the line sensors,
// with their state and the microseconds since now, which the script's
// handler table routes to handle; without, stop.
void tpbot_line_events(lua_State *L, int on, lua_CFunction handle);

// Milliseconds since the board started.
unsigned long tpbot_now_ms(void);

// Wait ms milliseconds, while the board's other work runs.
void tpbot_sleep_ms(long ms);

#ifdef __cplusplus
}
#endif

#endif
