/*
 * polymorphism_main.c
 */

#include <la/data.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
  (void)argc;
  (void)argv;

  const char* str0 = "Hello World!";
  const Data* abstr0 = init_data(str0,
                           strlen(str0) + 1,
                           display_string);

  const double dbl0 = 0.5;
  const Data* abstr1 = init_data(&dbl0,
                           sizeof dbl0,
                           display_double);

  const int num0 = 1;
  const Data* abstr2 = init_data(&num0,
                           sizeof num0,
                           display_int);

  display_data(abstr0);
  display_data(abstr1);
  display_data(abstr2);

  return EXIT_SUCCESS;
}
