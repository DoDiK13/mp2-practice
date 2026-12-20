#include "tqueue.h"

#include <gtest/gtest.h>
#include <utility>

TEST(TQueue, can_create_queue_with_positive_length)
{
    ASSERT_NO_THROW(TQueue<int> q(5));
}

TEST(TQueue, throws_when_create_queue_with_negative_length)
{
    ASSERT_ANY_THROW(TQueue<int> q(-5));
}

TEST(TQueue, cant_create_queue_with_zero_length)
{
    ASSERT_ANY_THROW(TQueue<int> q(0));
}



TEST(TQueue, can_create_copied_queue)
{
    TQueue<int> q(10);
    ASSERT_NO_THROW(TQueue<int> q1(q));
}

TEST(TQueue, copied_queue_is_equal_to_source_one)
{
    TQueue<int> q1(3);
    q1.push(1);
    q1.push(2);

    TQueue<int> q2(q1);

    ASSERT_EQ(q1, q2);
}

TEST(TQueue, copied_queue_has_its_own_memory)
{
    TQueue<int> q1(3);
    q1.push(1);
    q1.push(2);

    TQueue<int> q2(q1);

    q1.pop();
    q1.push(3);

    ASSERT_NE(q1, q2);
}

TEST(TQueue, can_copy_empty_queue)
{
    TQueue<int> q1(3);
    TQueue<int> q2(q1);

    ASSERT_TRUE(q2.isEmpty());
}



TEST(TQueue, can_move_queue)
{
    TQueue<int> q1(3);
    q1.push(1);
    q1.push(2);

    TQueue<int> q2(std::move(q1));

    ASSERT_EQ(2, q2.getCount());
}

TEST(TQueue, can_move_empty_queue)
{
    TQueue<int> q1(3);
    TQueue<int> q2(std::move(q1));

    ASSERT_TRUE(q2.isEmpty());
}

TEST(TQueue, moved_from_queue_becomes_empty)
{
    TQueue<int> q1(3);
    q1.push(1);

    TQueue<int> q2(std::move(q1));

    ASSERT_TRUE(q1.isEmpty());
}



TEST(TQueue, can_get_count_of_empty_queue)
{
    TQueue<int> q(5);
    ASSERT_EQ(0, q.getCount());
}

TEST(TQueue, can_get_count_of_not_empty_queue)
{
    TQueue<int> q(5);
    q.push(1);
    q.push(2);
    ASSERT_EQ(2, q.getCount());
}

TEST(TQueue, can_get_size)
{
    TQueue<int> q(5);
    ASSERT_EQ(5, q.getSize());
}



TEST(TQueue, can_check_is_empty)
{
    TQueue<int> q(1);
    ASSERT_TRUE(q.isEmpty());
}

TEST(TQueue, can_check_not_empty)
{
    TQueue<int> q(1);
    q.push(1);
    ASSERT_FALSE(q.isEmpty());
}

TEST(TQueue, can_check_not_full)
{
    TQueue<int> q(2);
    ASSERT_FALSE(q.isFull());
}

TEST(TQueue, can_check_is_full)
{
    TQueue<int> q(2);
    q.push(1);
    q.push(2);
    ASSERT_TRUE(q.isFull());
}



TEST(TQueue, can_push_element)
{
    TQueue<int> q(3);
    q.push(10);

    ASSERT_EQ(1, q.getCount());
}

TEST(TQueue, throws_when_push_to_full_queue)
{
    TQueue<int> q(2);
    q.push(1);
    q.push(2);

    ASSERT_ANY_THROW(q.push(3));
}



TEST(TQueue, can_pop_element)
{
    TQueue<int> q(3);
    q.push(10);

    ASSERT_EQ(10, q.pop());
}

TEST(TQueue, throws_when_pop_from_empty_queue)
{
    TQueue<int> q(3);
    ASSERT_ANY_THROW(q.pop());
}

TEST(TQueue, pop_decreases_count)
{
    TQueue<int> q(3);
    q.push(10);
    q.pop();

    ASSERT_EQ(0, q.getCount());
}



TEST(TQueue, fifo_first_pushed_is_first_popped)
{
    TQueue<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);

    ASSERT_EQ(1, q.pop());
}

TEST(TQueue, fifo_second_pushed_is_second_popped)
{
    TQueue<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);
    q.pop();

    ASSERT_EQ(2, q.pop());
}

TEST(TQueue, fifo_third_pushed_is_third_popped)
{
    TQueue<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);
    q.pop();
    q.pop();

    ASSERT_EQ(3, q.pop());
}

TEST(TQueue, queue_becomes_empty_after_poping_all)
{
    TQueue<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);

    q.pop();
    q.pop();
    q.pop();

    ASSERT_TRUE(q.isEmpty());
}



TEST(TQueue, can_assign_queue_to_itself)
{
    TQueue<int> q(3);
    q.push(1);
    q.push(2);

    ASSERT_NO_THROW(q = q);
}

TEST(TQueue, can_assign_queues_of_equal_size)
{
    TQueue<int> q1(3), q2(3);
    q1.push(1); q1.push(2);
    q2.push(3); q2.push(4);

    q1 = q2;

    ASSERT_EQ(q1, q2);
}

TEST(TQueue, assign_operator_changes_queue_size)
{
    TQueue<int> q1(5);
    q1.push(1); q1.push(2); q1.push(3);

    TQueue<int> q2(2);
    q2.push(4);

    q1 = q2;

    ASSERT_EQ(q1.getSize(), q2.getSize());
}

TEST(TQueue, can_assign_queues_of_different_size)
{
    TQueue<int> q1(5), q2(2);
    q1.push(1);
    q2.push(2);

    q1 = q2;

    ASSERT_EQ(q1, q2);
}

TEST(TQueue, can_assign_empty_queue)
{
    TQueue<int> q1(3);
    q1.push(1);

    TQueue<int> q2(3);

    q1 = q2;

    ASSERT_TRUE(q1.isEmpty());
}

TEST(TQueue, can_use_queue_after_assigning_empty)
{
    TQueue<int> q1(3);
    q1.push(1);
    q1.push(2);

    TQueue<int> q2(5);

    q1 = q2;
    q1.push(10);

    ASSERT_EQ(10, q1.pop());
}