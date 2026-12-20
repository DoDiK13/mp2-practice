#include "tproc.h"

#include <gtest/gtest.h>
#include <cstdlib>



TEST(TProc, can_create_proc_with_zero_rate)
{
    ASSERT_NO_THROW(TProc p(0.0));
}

TEST(TProc, can_create_proc_with_half_rate)
{
    ASSERT_NO_THROW(TProc p(0.5));
}

TEST(TProc, can_create_proc_with_max_rate)
{
    ASSERT_NO_THROW(TProc p(1.0));
}

TEST(TProc, throws_when_create_proc_with_negative_rate)
{
    ASSERT_ANY_THROW(TProc p(-0.1));
}

TEST(TProc, throws_when_create_proc_with_rate_above_one)
{
    ASSERT_ANY_THROW(TProc p(1.1));
}



TEST(TProc, new_proc_is_not_busy)
{
    TProc p(0.5);
    ASSERT_FALSE(p.IsProcBusy());
}

TEST(TProc, new_proc_has_no_job_id)
{
    TProc p(0.5);
    ASSERT_EQ(-1, p.GetJobId());
}



TEST(TProc, proc_is_busy_after_run_new_job)
{
    TProc p(0.5);
    p.RunNewJob(1);
    ASSERT_TRUE(p.IsProcBusy());
}



TEST(TProc, job_id_equals_passed_id)
{
    TProc p(0.5);
    p.RunNewJob(42);
    ASSERT_EQ(42, p.GetJobId());
}



TEST(TProc, run_new_job_on_free_proc_returns_one)
{
    TProc p(0.5);
    ASSERT_EQ(1, p.RunNewJob(1));
}

TEST(TProc, run_new_job_on_busy_proc_returns_zero)
{
    TProc p(0.5);
    p.RunNewJob(1);
    ASSERT_EQ(0, p.RunNewJob(2));
}

TEST(TProc, run_new_job_on_busy_proc_keeps_old_job_id)
{
    TProc p(0.5);
    p.RunNewJob(1);
    p.RunNewJob(2);
    ASSERT_EQ(1, p.GetJobId());
}



TEST(TProc, update_on_free_proc_returns_zero)
{
    TProc p(1.0);
    ASSERT_EQ(0, p.Update());
}

TEST(TProc, update_on_free_proc_keeps_job_id_minus_one)
{
    TProc p(1.0);
    p.Update();
    ASSERT_EQ(-1, p.GetJobId());
}



TEST(TProc, update_with_rate_one_returns_one)
{
    TProc p(1.0);
    p.RunNewJob(1);
    ASSERT_EQ(1, p.Update());
}

TEST(TProc, update_with_rate_one_frees_proc)
{
    TProc p(1.0);
    p.RunNewJob(1);
    p.Update();
    ASSERT_FALSE(p.IsProcBusy());
}

TEST(TProc, update_with_rate_one_resets_job_id)
{
    TProc p(1.0);
    p.RunNewJob(1);
    p.Update();
    ASSERT_EQ(-1, p.GetJobId());
}



TEST(TProc, update_with_rate_zero_returns_zero)
{
    TProc p(0.0);
    p.RunNewJob(1);
    ASSERT_EQ(0, p.Update());
}

TEST(TProc, update_with_rate_zero_keeps_proc_busy)
{
    TProc p(0.0);
    p.RunNewJob(1);
    p.Update();
    ASSERT_TRUE(p.IsProcBusy());
}

TEST(TProc, update_with_rate_zero_keeps_job_id)
{
    TProc p(0.0);
    p.RunNewJob(7);
    p.Update();
    ASSERT_EQ(7, p.GetJobId());
}

TEST(TProc, update_with_rate_zero_never_finishes)
{
    TProc p(0.0);
    p.RunNewJob(1);
    int finished = 0;
    for (int i = 0; i < 1000; ++i) {
        finished += p.Update();
    }
    ASSERT_EQ(0, finished);
}



TEST(TProc, update_with_half_rate_finishes_about_half)
{
    srand(42);
    int finished = 0;
    for (int i = 0; i < 10000; ++i) {
        TProc p(0.5);
        p.RunNewJob(i);
        finished += p.Update();
    }
    ASSERT_NEAR(5000, finished, 500);
}



TEST(TProc, higher_rate_finishes_more_jobs)
{
    srand(42);
    int low_finished = 0;
    for (int i = 0; i < 10000; ++i) {
        TProc p(0.1);
        p.RunNewJob(i);
        low_finished += p.Update();
    }

    srand(42);
    int high_finished = 0;
    for (int i = 0; i < 10000; ++i) {
        TProc p(0.9);
        p.RunNewJob(i);
        high_finished += p.Update();
    }

    ASSERT_GT(high_finished, low_finished);
}



TEST(TProc, can_run_new_job_after_previous_finished)
{
    TProc p(1.0);
    p.RunNewJob(1);
    p.Update();

    ASSERT_EQ(1, p.RunNewJob(2));
}

TEST(TProc, new_job_id_after_restart_is_stored)
{
    TProc p(1.0);
    p.RunNewJob(1);
    p.Update();
    p.RunNewJob(2);

    ASSERT_EQ(2, p.GetJobId());
}