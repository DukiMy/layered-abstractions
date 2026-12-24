/*
 * main.c 
 */

#include <stdio.h>
#include <string.h>
#include <la/stack.h>

int
main(int argc, char *argv[])
{
  (void)argc;
  (void)argv;

  Stack* test_stack = init_stack();
  printf("Size: %zu\n", get_size(test_stack));

  int i;
  for (i = 1; i < argc; i++)
  {
    push(
      test_stack,
      init_node(
        init_data(
          argv[i],
          strlen(argv[i]) + 1,
          display_string
        )
      )
    );
    push(
      test_stack,
      init_node(
        init_data(
          &i,
          sizeof(int),
          display_int
        )
      )
    );
    double dbl = (double)i/2;
    push(
      test_stack,
      init_node(
        init_data(
          &dbl,
          sizeof(double),
          display_double
        )
      )
    );

  }

  /*
   * The variable that comes out of 'pop' has 
   * to be tested before it is used. 
   * An untested variable willl result in 
   * undefined behaviour if it is popped out
   * of an empty stack.
   */
  while (get_size(test_stack) > 0)
  {
    display_data(peek(test_stack));
    destroy_node(pop(test_stack));
  }
  destroy_stack(test_stack);

  return 0;
}

