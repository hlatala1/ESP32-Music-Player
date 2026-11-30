
#include <unity.h>
#include "MusicPlayer.h"
#include "SDAudioSource.h"
#include "BluetoothAudioSource.h"
#include <stdexcept>

void setUp() {}
void tearDown() {}
class MockAudioSource : public IAudioSource {
public:
    bool play() override {
        return true;
    }

    bool pause() override {
        return true;
    }
};
class FailingAudioSource : public IAudioSource {
public:
    bool play() override {
        return false;
    }

    bool pause() override {
        return false;
    }
};

void test_default_volume() {
    MusicPlayer controller;
    TEST_ASSERT_EQUAL_INT(50, controller.getVolume());


}
void test_set_volume() {
    MusicPlayer controller;
    controller.setVolume(70);
    TEST_ASSERT_EQUAL_INT(70,controller.getVolume());
}
void test_volume_above_max() {
    MusicPlayer controller;
    controller.setVolume(120);
    TEST_ASSERT_EQUAL_INT(100,controller.getVolume());

}
void test_volume_below_min() {
    MusicPlayer controller;
    controller.setVolume(-20);
    TEST_ASSERT_EQUAL_INT(0,controller.getVolume());
}
void test_volume_at_min() {
    MusicPlayer controller;
    controller.setVolume(0);
    TEST_ASSERT_EQUAL_INT(0,controller.getVolume());
}
void test_volume_at_max() {
    MusicPlayer controller;
    controller.setVolume(100);
    TEST_ASSERT_EQUAL_INT(100,controller.getVolume());
}

void test_empty_library() {
    MusicPlayer library;
    TEST_ASSERT_EQUAL_INT(0, library.getTrackCount());
}

void test_add_single_track() {
    MusicPlayer library;
    library.addTrack("sample.mp3");
    TEST_ASSERT_EQUAL_INT(1, library.getTrackCount());
}

void test_add_multiple_tracks() {
    MusicPlayer library;
    library.addTrack("sample.mp3");
    library.addTrack("sample(1).mp3");
    library.addTrack("sample(2).mp3");
    TEST_ASSERT_EQUAL_INT(3, library.getTrackCount());


}

void test_duplicate_track() {
    MusicPlayer library;
    library.addTrack("sample.mp3");
    library.addTrack("sample.mp3");
    TEST_ASSERT_EQUAL_INT(1, library.getTrackCount());

}

void test_duplicate_after_other_tracks() {
    MusicPlayer library;
    library.addTrack("sample.mp3");
    library.addTrack("sample(1).mp3");
    library.addTrack("sample.mp3");
    TEST_ASSERT_EQUAL_INT(2, library.getTrackCount());

}

void test_case_sensitive_names() {
    MusicPlayer library;
    library.addTrack("sample.mp3");
    library.addTrack("Sample.mp3");
    TEST_ASSERT_EQUAL_INT(2, library.getTrackCount());

}
void test_empty_track_name() {
    MusicPlayer library;
    
    library.addTrack("");
    TEST_ASSERT_EQUAL_INT(0, library.getTrackCount());
}
void test_get_track() {
    MusicPlayer library;
    library.addTrack("sample.mp3");
    TEST_ASSERT_EQUAL_STRING("sample.mp3", library.getTrack(0).c_str());
}
void test_get_track_invalid_index() {
    MusicPlayer library;
    try {
        library.getTrack(5);
        TEST_FAIL_MESSAGE("Expected exception was not thrown");
    }
    catch (const std::out_of_range& e) {
    
    }
}
void test_player_with_sd_source() {
    MusicPlayer player;
    SDAudioSource sd;

    player.setAudioSource(sd);

    player.play();
    TEST_ASSERT_TRUE(sd.isPlaying());

}
void test_player_without_source() {
    MusicPlayer player;
   
    TEST_ASSERT_FALSE(player.play());
}
void test_player_pause_without_source() {
    MusicPlayer player;

    TEST_ASSERT_FALSE(player.pause());
}
void test_player_switch_source() {
    MusicPlayer player;
    SDAudioSource sd1;
    SDAudioSource sd2;

    player.setAudioSource(sd1);
    player.play();

    TEST_ASSERT_TRUE(sd1.isPlaying());

    player.setAudioSource(sd2);
    player.play();

    TEST_ASSERT_TRUE(sd2.isPlaying());
}
void test_player_with_mock_source() {
    MusicPlayer player;
    MockAudioSource mock;

    player.setAudioSource(mock);
    TEST_ASSERT_TRUE(player.play());
    TEST_ASSERT_TRUE(player.pause());

}
void test_player_with_failing_source() {
    MusicPlayer player;
    FailingAudioSource source;

    player.setAudioSource(source);

    TEST_ASSERT_FALSE(player.play());
    TEST_ASSERT_FALSE(player.pause());
}
void test_player_with_bluetooth_source() {
    MusicPlayer player;
    BluetoothAudioSource bluetooth;

    player.setAudioSource(bluetooth);

    // Bez połączenia nie można odtwarzać
    TEST_ASSERT_FALSE(player.play());

    bluetooth.setConnected(true);

    TEST_ASSERT_TRUE(player.play());
    TEST_ASSERT_TRUE(bluetooth.isPlaying());

    TEST_ASSERT_TRUE(player.pause());
    TEST_ASSERT_FALSE(bluetooth.isPlaying());
}

void test_bluetooth_disconnect() {
    BluetoothAudioSource bluetooth;

    bluetooth.setConnected(true);
    bluetooth.play();

    TEST_ASSERT_TRUE(bluetooth.isPlaying());

    bluetooth.setConnected(false);

    TEST_ASSERT_FALSE(bluetooth.isConnected());
    TEST_ASSERT_FALSE(bluetooth.isPlaying());
}

int main() {
    UNITY_BEGIN();
    
    RUN_TEST(test_player_switch_source);
    RUN_TEST(test_default_volume);
    RUN_TEST(test_set_volume);
    RUN_TEST(test_volume_above_max);
    RUN_TEST(test_volume_below_min);
    RUN_TEST(test_volume_at_max);
    RUN_TEST(test_volume_at_min);
    RUN_TEST(test_player_with_sd_source);
    RUN_TEST(test_player_without_source);
    RUN_TEST(test_player_pause_without_source);
    RUN_TEST(test_player_with_mock_source);
    RUN_TEST( test_player_switch_source);
    RUN_TEST(test_player_with_failing_source);
    RUN_TEST(test_player_with_bluetooth_source);
    RUN_TEST(test_bluetooth_disconnect);

    RUN_TEST(test_empty_library);
    RUN_TEST(test_add_single_track);
    RUN_TEST(test_add_multiple_tracks);
    RUN_TEST(test_duplicate_track);
    RUN_TEST(test_duplicate_after_other_tracks);
    RUN_TEST(test_case_sensitive_names);
    RUN_TEST(test_empty_track_name);
    RUN_TEST(test_get_track);
    RUN_TEST(test_get_track_invalid_index);

    return UNITY_END();
}
