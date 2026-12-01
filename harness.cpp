#define private public
#include "audio.cpp"
#include "display.cpp"
#include "rotary_menu.cpp"
#undef private

Storage storage;
bool Storage::sdReady(){return true;}
Media media;
Media::Media(){}
bool Media::playGIF(const char*){return true;}
bool Media::showImage(const char*){return true;}
void Media::update(){}
void Media::stop(){}

static void frame(const char* name){ printf("FRAME %s\n", name); }

int main(){
    display.tft.initR(0);
    RotaryMenu& m = rotaryMenu;

    for (int sel : {0, 2}) {
        char nm[32]; snprintf(nm, sizeof nm, "main%d", sel);
        frame(nm); m.state = RotaryMenu::MAIN_MENU; m.selected = sel; m.drawMainMenu();
    }

    const char* files[] = {"miyabi.bin","heart.bin","cat.bin","sakura.bin","stars.bin","moon.bin","rain.bin"};
    m.itemCount = 7;
    for (int i=0;i<7;i++) strcpy(m.itemNames[i], files[i]);
    frame("images"); m.state = RotaryMenu::IMAGE_MENU; m.selected = 3; m.drawFileMenu();

    const char* wavs[] = {"DICE AND ROLL.wav","jingle.wav"};
    m.itemCount = 2;
    for (int i=0;i<2;i++) strcpy(m.itemNames[i], wavs[i]);
    frame("audiolist"); m.state = RotaryMenu::AUDIO_MENU; m.selected = 0; m.drawFileMenu();

    m.itemCount = 0;
    frame("empty"); m.selected = 0; m.drawFileMenu();

#if MAI_ENABLE_AUDIO
    // audio screen
    strcpy(curPath, "/media/audio/DICE AND ROLL.wav");
    playing = true; framesTotal = 1000; framesPushed = 450; rbHead = rbTail = 0;
    g_ms = 1234;
    frame("audioplay"); volumePercent = 55; m.drawAudioScreen();

#endif

    frame("clock"); g_ms = 3723000; clockFrameDrawn = false; m.drawClock();
    frame("wait"); waitFrameDrawn = false; g_ms += 1000; m.drawWait();
    return 0;
}
