#include <gtest/gtest.h>
#include "queue.h"
#include "cluster.h"
#define _SILENCE_TR1_NAMESPACE_DEPRECATION_WARNING
#define _CRT_SECURE_NO_WARNINGS
TEST(TQueueTest, CreateValidCapacity) {
    EXPECT_NO_THROW(TQueue<int> q(5));
}
TEST(TQueueTest, CreateZeroCapacityThrows) {
    EXPECT_ANY_THROW(TQueue<int> q(0));
}
TEST(TQueueTest, InitiallyEmpty) {
    TQueue<int> q(5);
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_EQ(q.Size(), 0);
}
TEST(TQueueTest, InitiallyNotFull) {
    TQueue<int> q(5);
    EXPECT_FALSE(q.IsFull());
}
TEST(TQueueTest, PushIncreasesSize) {
    TQueue<int> q(5);
    EXPECT_TRUE(q.Push(10));
    EXPECT_EQ(q.Size(), 1);
}
TEST(TQueueTest, PopReturnsFifoOrder) {
    TQueue<int> q(5);
    q.Push(1); q.Push(2); q.Push(3);
    EXPECT_EQ(q.Pop(), 1);
    EXPECT_EQ(q.Pop(), 2);
    EXPECT_EQ(q.Pop(), 3);
}
TEST(TQueueTest, PopOnEmptyThrows) {
    TQueue<int> q(5);
    EXPECT_ANY_THROW(q.Pop());
}
TEST(TQueueTest, FrontDoesNotRemove) {
    TQueue<int> q(5);
    q.Push(7); q.Push(8);
    EXPECT_EQ(q.Front(), 7);
    EXPECT_EQ(q.Size(), 2);
}
TEST(TQueueTest, PushReturnsFalseWhenFull) {
    TQueue<int> q(2);
    EXPECT_TRUE(q.Push(1));
    EXPECT_TRUE(q.Push(2));
    EXPECT_FALSE(q.Push(3));
    EXPECT_TRUE(q.IsFull());
}
TEST(TQueueTest, ClearEmptiesQueue) {
    TQueue<int> q(5);
    q.Push(1); q.Push(2);
    q.Clear();
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_EQ(q.Size(), 0);
}

static SimulationParams makeParams(int T = 100, int k = 4, int S = 10, double q = 0.5,
    int minD = 1, int maxD = 5, unsigned seed = 42) {
    SimulationParams p;
    p.T = T; p.k = k; p.S = S; p.q = q;
    p.minDur = minD; p.maxDur = maxD; p.seed = seed;
    return p;
}

TEST(ClusterTest, ValidateGoodParams) {
    std::string err;
    EXPECT_TRUE(TClusterSimulator::ValidateParams(makeParams(), err));
}
TEST(ClusterTest, ValidateBadT) {
    std::string err;
    EXPECT_FALSE(TClusterSimulator::ValidateParams(makeParams(5), err));
}
TEST(ClusterTest, ValidateBadK) {
    std::string err;
    EXPECT_FALSE(TClusterSimulator::ValidateParams(makeParams(100, 0), err));
}
TEST(ClusterTest, ValidateBadS) {
    std::string err;
    EXPECT_FALSE(TClusterSimulator::ValidateParams(makeParams(100, 4, 1), err));
}
TEST(ClusterTest, ValidateBadQZero) {
    std::string err;
    EXPECT_FALSE(TClusterSimulator::ValidateParams(makeParams(100, 4, 10, 0.0), err));
}
TEST(ClusterTest, ValidateBadQMoreThanOne) {
    std::string err;
    EXPECT_FALSE(TClusterSimulator::ValidateParams(makeParams(100, 4, 10, 1.5), err));
}
TEST(ClusterTest, AppearedCountNonNegative) {
    TClusterSimulator s(makeParams());
    auto st = s.Run();
    EXPECT_GE(st.appeared, 0);
}
TEST(ClusterTest, AppearedEqualsTWhenQOne) {
    TClusterSimulator s(makeParams(50, 1, 1000, 1.0, 1, 1, 7));
    auto st = s.Run();
    EXPECT_EQ(st.appeared, 50);
}
TEST(ClusterTest, NoRejectsIfQueueHuge) {
    TClusterSimulator s(makeParams(50, 1, 50, 1.0, 1, 1, 7));
    auto st = s.Run();
    EXPECT_EQ(st.rejected, 0);
}
TEST(ClusterTest, LoadInRange) {
    TClusterSimulator s(makeParams(200, 4, 20, 0.5, 1, 3, 42));
    auto st = s.Run();
    EXPECT_GE(st.avgLoadPct, 0.0);
    EXPECT_LE(st.avgLoadPct, 100.0);
}
TEST(ClusterTest, IdleTicksWithinRange) {
    TClusterSimulator s(makeParams(100, 4, 10, 0.00001, 1, 1, 1));
    auto st = s.Run();
    EXPECT_GE(st.idleTicks, 0);
    EXPECT_LE(st.idleTicks, 100);
}
TEST(ClusterTest, SameSeedSameResult) {
    TClusterSimulator s1(makeParams(200, 4, 10, 0.5, 1, 5, 999));
    TClusterSimulator s2(makeParams(200, 4, 10, 0.5, 1, 5, 999));
    auto a = s1.Run();
    auto b = s2.Run();
    EXPECT_EQ(a.appeared, b.appeared);
    EXPECT_EQ(a.completed, b.completed);
    EXPECT_EQ(a.rejected, b.rejected);
    EXPECT_EQ(a.leftInQueue, b.leftInQueue);
}
TEST(ClusterTest, CompletedNotMoreThanAppeared) {
    TClusterSimulator s(makeParams(200, 4, 10, 0.5, 1, 3, 42));
    auto st = s.Run();
    EXPECT_LE(st.completed, st.appeared);
}
TEST(ClusterTest, LeftInQueueNotMoreThanCapacity) {
    TClusterSimulator s(makeParams(200, 4, 10, 0.5, 1, 3, 42));
    auto st = s.Run();
    EXPECT_LE(st.leftInQueue, 10);
}


