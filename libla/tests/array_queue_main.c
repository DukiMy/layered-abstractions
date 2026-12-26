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

  QueueHead* arr = init_array_queue(4);

  a_enqueue(arr, init_data(str0, strlen(str0) + 1, display_string));
  a_enqueue(arr, init_data(str1, strlen(str1) + 1, display_string));
  a_enqueue(arr, init_data(str2, strlen(str2) + 1, display_string));
  a_enqueue(arr, init_data(str3, strlen(str3) + 1, display_string));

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
