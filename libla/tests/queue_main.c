#include <la/data.h>
#include <la/single_link_node.h>
#include <la/queue.h>
#include <stdio.h>
#include <string.h>

int
main(int argc, char** argv)
{
  (void)argc;
  Data* data = init_data(
          argv[1],
          strlen(argv[1]) + 1,
          display_string);

  Queue* queue = init_queue(data);

  const char* arr[] = {"hello", "two", "three", "four"};

  for (size_t i = 0; i < 4; i++) {
    enqueue(queue, init_node(init_data(arr[i], strlen(arr[i]) + 1, display_string)));
  }

  display_data(get_data(dequeue(queue)));
  display_data(get_data(dequeue(queue)));
  display_data(get_data(dequeue(queue)));
  display_data(get_data(dequeue(queue)));
  display_data(get_data(dequeue(queue)));
}
