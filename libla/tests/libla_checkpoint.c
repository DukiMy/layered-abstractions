/* C99. Run first on 33e2f08, then with -DLA_SPLIT after the API migration.
 Compile with assertions enabled. Keep mutations outside assert(). */
#include <la/array_queue.h>
#include <la/data.h>
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef LA_SPLIT
#include <la/data_ops.h>
#endif
#ifdef NDEBUG
#error Enable assertions for this test
#endif

static Data* make_int(int x)
{
#ifdef LA_SPLIT
  Data* p = init_data(&x, sizeof x);
#else
  Data* p = init_data(&x, sizeof x, display_int);
#endif
  assert(p != NULL);
  return p;
}

static void drop(Data* p)
{
  int ok = destroy_data(p);
  assert(ok);
}

static void ring_test(size_t cap)
{
  QueueHead* q = init_array_queue(cap);
  assert(q != NULL);

  Data* items[65];
  Data* empty = a_dequeue(q);
  assert(empty == NULL && a_queue_peek(q) == NULL);

  for (size_t i = 0; i < 65; ++i)
  {
    items[i] = make_int((int)i);
    if (i >= cap) 
    {
      /* The rejected pointer stays mine. Retry after removing one. */
      if (i == cap)
      {
        int accepted = a_enqueue(q, items[i]);
        assert(!accepted);
      }

      assert(a_queue_peek(q) == items[i - cap]);
      Data* first = a_dequeue(q);
      assert(first == items[i - cap]);
      drop(first);
    }
    int ok = a_enqueue(q, items[i]);
    assert(ok);
  }

  for (size_t i = 65 - cap; i < 65; ++i)
  {
    Data* first = a_dequeue(q);
    assert(first == items[i]);
    drop(first);
  }
  assert(a_queue_peek(q) == NULL);

  Data* last = make_int(71);
  int ok = a_enqueue(q, last);
  assert(ok && a_queue_peek(q) == last);

  ok = destroy_a_queue(q); /* q still owns last. */
  assert(ok);
}

#ifdef LA_SPLIT
static void order_test(void)
{
  int source = INT_MIN;
  Data* a = init_data(&source, sizeof source);
  source = INT_MAX;
  Data* b = make_int(source);
  Data* c = make_int(INT_MIN);
  assert(a != NULL);
  int order = 9;
  int ok = compare_data(a, b, &LA_INT_OPS, &order);
  assert(ok && order < 0);
  ok = compare_data(b, a, &LA_INT_OPS, &order);
  assert(ok && order > 0);
  ok = compare_data(a, c, &LA_INT_OPS, &order);
  assert(ok && order == 0);
  order = 9;
  ok = compare_data(NULL, b, &LA_INT_OPS, &order);
  assert(!ok && order == 9);
  assert(max_data(a, b, &LA_INT_OPS) == b);
  assert(max_data(b, a, &LA_INT_OPS) == b);
  assert(max_data(a, c, &LA_INT_OPS) == a);
  drop(a);
  drop(b);
  drop(c);
}
#endif

int main(void)
{
  for (size_t cap = 1; cap <= 10; ++cap)
  {
    ring_test(cap);
  }
  puts("PASS: FIFO, wraparound, rejection, drain and reuse");
#ifdef LA_SPLIT
  order_test();
  puts("PASS: copied value, ordering, failure and borrowed maximum");
#else
  puts("Baseline only. Comparison tests require -DLA_SPLIT.");
#endif
  return EXIT_SUCCESS;
}
