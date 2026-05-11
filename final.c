#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ----------- LINKED LIST FOR SONGS -----------
struct Song {
    char name[100];
    struct Song* next;
};

// ----------- STACK FOR HISTORY -----------
struct Stack {
    char song[100];
    struct Stack* next;
};

// ----------- TREE FOR MOODS -----------
struct MoodNode {
    char mood[20];
    struct Song* songList;
    struct MoodNode* left;
    struct MoodNode* right;
};

// ----------- GLOBAL HISTORY STACK -----------
struct Stack* history = NULL;

// ----------- PUSH INTO STACK -----------
struct Stack* push(struct Stack* top, char song[]) {

    struct Stack* temp =
        (struct Stack*)malloc(sizeof(struct Stack));

    if (temp == NULL) {
        printf("Memory Allocation Failed\n");
        return top;
    }

    strcpy(temp->song, song);

    temp->next = top;

    return temp;
}

// ----------- ADD SONG TO LINKED LIST -----------
struct Song* addSong(struct Song* head,
                     char song[]) {

    struct Song* temp =
        (struct Song*)malloc(sizeof(struct Song));

    if (temp == NULL) {
        printf("Memory Allocation Failed\n");
        return head;
    }

    strcpy(temp->name, song);

    temp->next = NULL;

    if (head == NULL)
        return temp;

    struct Song* p = head;

    while (p->next != NULL)
        p = p->next;

    p->next = temp;

    return head;
}

// ----------- CREATE MOOD NODE -----------
struct MoodNode* createMood(char mood[]) {

    struct MoodNode* temp =
        (struct MoodNode*)malloc(sizeof(struct MoodNode));

    if (temp == NULL) {
        printf("Memory Allocation Failed\n");
        return NULL;
    }

    strcpy(temp->mood, mood);

    temp->songList = NULL;

    temp->left = temp->right = NULL;

    return temp;
}

// ----------- INSERT MOOD INTO TREE -----------
struct MoodNode* insertMood(struct MoodNode* root,
                            char mood[]) {

    if (root == NULL)
        return createMood(mood);

    if (strcmp(mood, root->mood) < 0)
        root->left = insertMood(root->left, mood);

    else if (strcmp(mood, root->mood) > 0)
        root->right = insertMood(root->right, mood);

    return root;
}

// ----------- SEARCH MOOD -----------
struct MoodNode* searchMood(struct MoodNode* root,
                            char mood[]) {

    if (root == NULL ||
        strcmp(root->mood, mood) == 0)
        return root;

    if (strcmp(mood, root->mood) < 0)
        return searchMood(root->left, mood);

    return searchMood(root->right, mood);
}

// ----------- PLAY SONG -----------
void playSong(char song[]) {

    char command[250];

    sprintf(command,
            "open \"%s\"",
            song);

    system(command);
}

// ----------- SHOW HISTORY -----------
void showHistory() {

    struct Stack* temp = history;

    if (temp == NULL) {

        printf("\nNo Songs Played Yet\n");

        return;
    }

    printf("\n===== Recently Played Songs =====\n");

    while (temp != NULL) {

        printf("%s\n",
               temp->song);

        temp = temp->next;
    }
}

// ----------- PLAY SONG LIST -----------
void playSongs(struct Song* head) {

    int choice;

    if (head == NULL) {

        printf("No Songs Available\n");
        return;
    }

    while (head != NULL) {

        printf("\nNow Playing: %s\n",
               head->name);

        playSong(head->name);

        // Store song in history stack
        history = push(history,
                       head->name);

        while (1) {

            printf("\n===== Song Controls =====\n");

            printf("1. Next Song\n");
            printf("2. Replay Song\n");
            printf("3. Pause Song\n");
            printf("4. Stop Song\n");
            printf("5. View History\n");

            printf("Enter Choice: ");

            // -------- INPUT VALIDATION --------
            if (scanf("%d", &choice) != 1) {

                printf("Invalid Input. Enter Numbers Only.\n");

                while (getchar() != '\n');

                continue;
            }

            getchar();

            // -------- NEXT SONG --------
            if (choice == 1) {

                system(
                "osascript -e 'tell application \"Music\" to stop'"
                );

                head = head->next;

                break;
            }

            // -------- REPLAY SONG --------
            else if (choice == 2) {

                system(
                "osascript -e 'tell application \"Music\" to stop'"
                );

                printf("Replaying Song...\n");

                playSong(head->name);
            }

            // -------- PAUSE SONG --------
            else if (choice == 3) {

                system(
                "osascript -e 'tell application \"Music\" to pause'"
                );

                printf("Song Paused\n");

                printf("Press ENTER To Resume...");
                getchar();

                system(
                "osascript -e 'tell application \"Music\" to play'"
                );
            }

            // -------- STOP SONG --------
            else if (choice == 4) {

                system(
                "osascript -e 'tell application \"Music\" to stop'"
                );

                printf("Song Stopped\n");

                return;
            }

            // -------- VIEW HISTORY --------
            else if (choice == 5) {

                showHistory();
            }

            else {

                printf("Invalid Choice\n");
            }
        }
    }

    printf("\nPlaylist Finished\n");
}

// ----------- MAIN FUNCTION -----------
int main() {

    struct MoodNode* root = NULL;

    char userMood[20];

    int continueChoice;
    int historyChoice;

    // -------- INSERT MOODS --------
    root = insertMood(root, "happy");
    root = insertMood(root, "sad");
    root = insertMood(root, "relaxed");

    // -------- HAPPY SONGS --------
    searchMood(root, "happy")->songList =
        addSong(
            searchMood(root, "happy")->songList,
            "happy1.mp3"
        );

    searchMood(root, "happy")->songList =
        addSong(
            searchMood(root, "happy")->songList,
            "happy2.mp3"
        );

    searchMood(root, "happy")->songList =
        addSong(
            searchMood(root, "happy")->songList,
            "happy3.mp3"
        );

    // -------- SAD SONGS --------
    searchMood(root, "sad")->songList =
        addSong(
            searchMood(root, "sad")->songList,
            "sad1.mp3"
        );

    searchMood(root, "sad")->songList =
        addSong(
            searchMood(root, "sad")->songList,
            "sad2.mp3"
        );

    // -------- RELAXED SONGS --------
    searchMood(root, "relaxed")->songList =
        addSong(
            searchMood(root, "relaxed")->songList,
            "relax1.mp3"
        );

    searchMood(root, "relaxed")->songList =
        addSong(
            searchMood(root, "relaxed")->songList,
            "relax2.mp3"
        );

    // -------- MAIN LOOP --------
    while (1) {

        printf("\n===== Mood Based Music Player =====\n");

        printf("\nAvailable Moods:\n");
        printf("1. happy\n");
        printf("2. sad\n");
        printf("3. relaxed\n");

        printf("\nEnter Mood: ");

        scanf("%19s", userMood);

        getchar();

        struct MoodNode* selectedMood =
            searchMood(root, userMood);

        if (selectedMood != NULL) {

            playSongs(selectedMood->songList);

        } else {

            printf("\nMood Not Found\n");
            printf("Please Enter Valid Mood\n");
        }

        // -------- ASK HISTORY --------
        while (1) {

            printf("\nDo You Want To View Song History?\n");

            printf("1. Yes\n");
            printf("2. No\n");

            printf("Enter Choice: ");

            if (scanf("%d", &historyChoice) != 1) {

                printf("Invalid Input\n");

                while (getchar() != '\n');

                continue;
            }

            getchar();

            if (historyChoice == 1) {

                showHistory();
                break;
            }

            else if (historyChoice == 2) {

                break;
            }

            else {

                printf("Enter Only 1 or 2\n");
            }
        }

        // -------- CONTINUE OR EXIT --------
        while (1) {

            printf("\n1. Choose Another Mood\n");
            printf("2. Exit\n");

            printf("Enter Choice: ");

            if (scanf("%d", &continueChoice) != 1) {

                printf("Invalid Input\n");

                while (getchar() != '\n');

                continue;
            }

            getchar();

            if (continueChoice == 1) {

                break;
            }

            else if (continueChoice == 2) {

                system(
                "osascript -e 'tell application \"Music\" to stop'"
                );

                printf("\nThank You For Using Music Player!\n");

                return 0;
            }

            else {

                printf("Enter Only 1 or 2\n");
            }
        }
    }

    return 0;
}