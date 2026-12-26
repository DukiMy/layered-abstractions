#include <la/array_queue.h>
#include <la/data.h>
#include <string.h>

int
main(int argc, char** argv)
{
  (void)argc;
  (void)argv;

  const char* str0 = "hello";
  const char* str1 = "world";
  const char* str2 = "one";
  const char* str3 = "two";
  const double dbl0 = 0.5;
  const int num0 = 1;

  QueueHead* arr = init_array_queue(4);

  a_enqueue(arr, init_data(str0, strlen(str0) + 1, display_string));
  a_enqueue(arr, init_data(str1, strlen(str1) + 1, display_string));
  a_enqueue(arr, init_data(str2, strlen(str2) + 1, display_string));
  a_enqueue(arr, init_data(str3, strlen(str3) + 1, display_string));
  a_enqueue(arr, init_data(&dbl0, sizeof(dbl0), display_double));
  a_enqueue(arr, init_data(&num0, sizeof(num0), display_int));

  display_data(a_dequeue(arr));
  display_data(a_dequeue(arr));
  display_data(a_dequeue(arr));
  display_data(a_dequeue(arr));
  display_data(a_dequeue(arr));
  display_data(a_dequeue(arr));

  a_enqueue(arr, init_data(str0, strlen(str0) + 1, display_string));
  a_enqueue(arr, init_data(str1, strlen(str1) + 1, display_string));

  display_data(a_dequeue(arr));
  display_data(a_dequeue(arr));

  display_data(a_dequeue(arr));
}
