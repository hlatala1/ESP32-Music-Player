#include <unity.h>
#include "SDAudioSource.h"

void setUp() {}
void tearDown() {}

void test_initial_state() {
    SDAudioSource source;
    TEST_ASSERT_FALSE(source.isPlaying());

}

void test_play() {
    SDAudioSource source;
    source.play();
    TEST_ASSERT_TRUE(source.isPlaying());
}

void test_pause() {
    SDAudioSource source;
    source.play();
    source.pause();
    TEST_ASSERT_FALSE(source.isPlaying());
}

void test_play_twice() {
    SDAudioSource source;

    source.play();
    source.play();

    TEST_ASSERT_TRUE(source.isPlaying());
}

void test_pause_twice() {
    SDAudioSource source;

    source.play();
    source.pause();
    source.pause();

    TEST_ASSERT_FALSE(source.isPlaying());
}


int main() {
    UNITY_BEGIN();

    RUN_TEST(test_initial_state);
    RUN_TEST(test_play);
    RUN_TEST(test_pause);
    RUN_TEST(test_play_twice);
    RUN_TEST(test_pause_twice);

    return UNITY_END();
    
}