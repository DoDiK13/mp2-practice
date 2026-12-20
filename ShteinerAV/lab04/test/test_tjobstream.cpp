#include "tjobstream.h"

#include <gtest/gtest.h>
#include <cstdlib>



TEST(TJobStream, can_create_stream_with_zero_intensity)
{
    ASSERT_NO_THROW(TJobStream s(0.0));
}

TEST(TJobStream, can_create_stream_with_half_intensity)
{
    ASSERT_NO_THROW(TJobStream s(0.5));
}

TEST(TJobStream, can_create_stream_with_max_intensity)
{
    ASSERT_NO_THROW(TJobStream s(1.0));
}

TEST(TJobStream, throws_when_create_stream_with_negative_intensity)
{
    ASSERT_ANY_THROW(TJobStream s(-0.1));
}

TEST(TJobStream, throws_when_create_stream_with_intensity_above_one)
{
    ASSERT_ANY_THROW(TJobStream s(1.1));
}



TEST(TJobStream, zero_intensity_first_call_returns_minus_one)
{
    TJobStream s(0.0);
    ASSERT_EQ(-1, s.GetNewJob());
}

TEST(TJobStream, zero_intensity_always_returns_minus_one)
{
    TJobStream s(0.0);
    int minus_ones = 0;
    for (int i = 0; i < 100; ++i) {
        minus_ones += (s.GetNewJob() == -1) ? 1 : 0;
    }
    ASSERT_EQ(100, minus_ones);
}



TEST(TJobStream, max_intensity_first_call_returns_job)
{
    TJobStream s(1.0);
    ASSERT_NE(-1, s.GetNewJob());
}

TEST(TJobStream, max_intensity_first_job_has_id_one)
{
    TJobStream s(1.0);
    ASSERT_EQ(1, s.GetNewJob());
}

TEST(TJobStream, max_intensity_second_job_has_id_two)
{
    TJobStream s(1.0);
    s.GetNewJob();
    ASSERT_EQ(2, s.GetNewJob());
}

TEST(TJobStream, max_intensity_third_job_has_id_three)
{
    TJobStream s(1.0);
    s.GetNewJob();
    s.GetNewJob();
    ASSERT_EQ(3, s.GetNewJob());
}

TEST(TJobStream, max_intensity_always_returns_job)
{
    TJobStream s(1.0);
    int valid = 0;
    for (int i = 0; i < 100; ++i) {
        valid += (s.GetNewJob() != -1) ? 1 : 0;
    }
    ASSERT_EQ(100, valid);
}

TEST(TJobStream, max_intensity_after_100_calls_returns_100)
{
    TJobStream s(1.0);
    int last_id = 0;
    for (int i = 0; i < 100; ++i) {
        last_id = s.GetNewJob();
    }
    ASSERT_EQ(100, last_id);
}



TEST(TJobStream, half_intensity_produces_about_half_jobs)
{
    srand(42);
    TJobStream s(0.5);
    int jobs = 0;
    for (int i = 0; i < 10000; ++i) {
        jobs += (s.GetNewJob() != -1) ? 1 : 0;
    }
    ASSERT_NEAR(5000, jobs, 500);
}

TEST(TJobStream, higher_intensity_produces_more_jobs)
{
    srand(42);
    TJobStream low(0.1);
    int low_jobs = 0;
    for (int i = 0; i < 10000; ++i) {
        low_jobs += (low.GetNewJob() != -1) ? 1 : 0;
    }

    srand(42);
    TJobStream high(0.9);
    int high_jobs = 0;
    for (int i = 0; i < 10000; ++i) {
        high_jobs += (high.GetNewJob() != -1) ? 1 : 0;
    }

    ASSERT_GT(high_jobs, low_jobs);
}