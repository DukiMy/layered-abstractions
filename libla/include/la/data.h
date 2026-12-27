/*
 * data.c
 *
 * The data object is owned by the instantiator.
 *
 * +---------------+
 * |      dp*      | <- head
 * +-----+---------+
 * | len | display |
 * +-----+---------+
 *
 * The object needs to be extended at some point.
 * There needs to be a way to compare, clone and
 * destroy each of the concrete datatypes.
 *
 * Suggested structure.
 * +---------------+
 * |      dp*      | <- head, init at instantiator.
 * +-----+---------+ -+
 * | len | display |  |
 * +-----+---------+  |
 * |    compare    |  }--> Needs to be set by the instantiator.
 * +---------------+  |
 * |    destroy    |  |
 * +---------------+  |
 * |     clone     |  |
 * +---------------+ -+
 */

#ifndef LA_DATA_H
#define LA_DATA_H

#include <stdlib.h>

typedef struct Data Data;

/**
 * Whoever initialized this object, also owns it.
 * 
 * Must be checked for NULL return value. If NULL 
 * has been returned, consider the operation a failure.
 * See errorlog for failure specifics.
 *
 * Should be namelessly instantiated at entry to the 
 * container, e.g. queue, stack, etc.
 *
 * Should be destroyed at exit.
 *
 * Ensures alocation of memory for the object and its
 * constituents if the return value is non-NULL.
 * Valiedates the pointer being empty and the length 
 * neing zero.
 */
Data*
init_data(const void* abstr_p,
          size_t len,
          void (*display)(const void*));

/**
 * Improper initialization will result in 
 * 1 being returned (a false stdbool).
 *
 * Displays the data on the terminal
 */
int
display_data(const Data* data);

/**
 * Improper initialization will result in 
 * 1 being returns (a false stdbool).
 *
 * Compares two units of data.
 */
void*
compare_data(const Data* lhs, const Data* rhs);

/**
 * Allthough a NULL pointer can be sent to 
 * 'free()', this will return a false 
 * boolean and an error will be logged with
 * EINVAL as errno.
 */
int
destroy_data(Data* data);

/**
 * Checks for invalid argument.
 * If argument is invalid, the function
 * will halt its operation prematurely 
 * and an error will be logged with errno
 * EINVAL.
 *
 * Displays an int to the terminal.
 */
void
display_int(const void* val);

/**
 * Checks for invalid argument.
 * If argument is invalid, the function
 * will halt its operation prematurely 
 * and an error will be logged with errno
 * EINVAL.
 *
 * Displays a double to the terminal.
 */
void
display_double(const void* val);

/**
 * Checks for invalid argument.
 * If argument is invalid, the function
 * will halt its operation prematurely 
 * and an error will be logged with errno
 * EINVAL.
 *
 * Displays a string to the terminal.
 */
void
display_string(const void* val);

/**
 * 
 */
int
compare_int(const void* rhs, const void* lhs);

#endif /* ifndef LA_DATA_H */
