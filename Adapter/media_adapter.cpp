#include <iostream>
#include <string>

class AdvancedMediaPlayer {
public:
    void playVlc(std::string fileName) {
        std::cout << "plays VLC file: " << fileName << std::endl;
    }
    void playMp4(std::string fileName) {
        std::cout << "plays MP4 file: " << fileName << std::endl;
    }
};


class MediaPlayer {
public:
    virtual void play(std::string audioType, std::string fileName) = 0;
    virtual ~MediaPlayer() = default;
};


class MediaAdapter : public MediaPlayer {
private:
    AdvancedMediaPlayer* advancedMusicPlayer;
public:
    MediaAdapter(AdvancedMediaPlayer* player) : advancedMusicPlayer(player) {}
    
    void play(std::string audioType, std::string fileName) override {
        if (audioType == "vlc") {
            advancedMusicPlayer->playVlc(fileName);
        } else if (audioType == "mp4") {
            advancedMusicPlayer->playMp4(fileName);
        } else {
            std::cout << "Չաջակցվող ֆորմատ: " << audioType << std::endl;
        }
    }
};

int main() {
    AdvancedMediaPlayer advancedPlayer;
    MediaAdapter adapter(&advancedPlayer);
    
   
    adapter.play("mp4", "video_tutorial.mp4");
    adapter.play("vlc", "movie.vlc");
    
    return 0;
}
