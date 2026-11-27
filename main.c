#include <stdio.h>
#include <string.h>
#include <windows.h> // Required for Windows Multimedia API

#pragma comment(lib, "winmm.lib")

void showMenu() {
    printf("\n=============================\n");
    printf("   🎵 AUDIO PLAYER 🎵 \n");
    printf("=============================\n");
    printf("1. Search & Play Song\n");
    printf("2. Pause Song\n");
    printf("3. Resume Song\n");
    printf("4. Stop Song\n");
    printf("5. Exit\n");
    printf("-----------------------------\n");
    printf("Enter your choice (1-5): ");
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    int choice;
    char searchQuery[256];
    char command[512];

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            printf("\n⚠️ Invalid input! Please enter a number between 1 and 5.\n");
            while(getchar() != '\n'); 
            continue;
        }

        switch(choice) {
           case 1:
                while(getchar() != '\n'); 

                printf("Enter song name to search: ");
                fgets(searchQuery, sizeof(searchQuery), stdin);
                searchQuery[strcspn(searchQuery, "\r\n")] = 0; // Remove newline

                mciSendString("stop myMusic", NULL, 0, 0);
                mciSendString("close myMusic", NULL, 0, 0);

                sprintf(command, "py search_song.py \"%s\"", searchQuery);
                system(command);


                MCIERROR err = mciSendString("open \"downloaded.mp3\" type mpegvideo alias myMusic", NULL, 0, 0);
                if (err != 0) {
                    printf("\n❌ Error playing the downloaded audio file.\n");
                } else {
                    mciSendString("play myMusic", NULL, 0, 0);
                    printf("\n▶ Now Playing your search result!\n");
                }
                break;

            case 2:
                mciSendString("pause myMusic", NULL, 0, 0);
                printf("\n⏸ Paused.\n");
                break;

            case 3:
                mciSendString("resume myMusic", NULL, 0, 0);
                printf("\n▶ Resumed.\n");
                break;

            case 4:
                mciSendString("stop myMusic", NULL, 0, 0);
                mciSendString("seek myMusic to start", NULL, 0, 0);
                printf("\n⏹ Stopped and reset to the beginning.\n");
                break;

            case 5:
                mciSendString("close myMusic", NULL, 0, 0);
                printf("\n👋 Exiting player.\n");
                break;

            default:
                printf("\n⚠️ Invalid choice. Please choose between 1 and 5.\n");
        }
    } while(choice != 5);

    return 0;
}