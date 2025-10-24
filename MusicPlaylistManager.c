#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// -------------------- Structures --------------------

struct Song {
    char title[50];
    char artist[50];
    struct Song* next;
    struct Song* prev;
};

struct History {
    char title[50];
    char artist[50];
    struct History* next;
    struct History* prev;
};

// -------------------- Global Pointers --------------------

struct Song* head = NULL;      // Playlist head
struct Song* current = NULL;   // Current playing song

struct History* histHead = NULL; // History head
struct History* histTail = NULL; // History tail

// -------------------- Function Prototypes --------------------

struct Song* createSong(char[], char[]);
void addSong();
void deleteSong();
void displayPlaylist();
void playNext();
void playPrevious();
void addToHistory(struct Song*);
void displayHistory();
void shufflePlay();

// -------------------- Functions --------------------

// Create a new song node
struct Song* createSong(char title[], char artist[]) {
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    strcpy(newSong->title, title);
    strcpy(newSong->artist, artist);
    newSong->next = NULL;
    newSong->prev = NULL;
    return newSong;
}

// Add song to end of playlist
void addSong() {
    char title[50], artist[50];
    printf("Enter Song Title: ");
    scanf(" %[^\n]", title);
    printf("Enter Artist Name: ");
    scanf(" %[^\n]", artist);

    struct Song* newSong = createSong(title, artist);

    if(head == NULL) {
        head = newSong;
        current = head;
    } else {
        struct Song* temp = head;
        while(temp->next != NULL)
            temp = temp->next;
        temp->next = newSong;
        newSong->prev = temp;
    }

    printf("Song added successfully!\n");
}

// Delete song by title
void deleteSong() {
    if(head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    char title[50];
    printf("Enter Song Title to delete: ");
    scanf(" %[^\n]", title);

    struct Song* temp = head;
    while(temp != NULL && strcmp(temp->title, title) != 0)
        temp = temp->next;

    if(temp == NULL) {
        printf("Song not found!\n");
        return;
    }

    if(temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if(temp->next != NULL)
        temp->next->prev = temp->prev;

    if(current == temp)
        current = temp->next ? temp->next : temp->prev;

    free(temp);
    printf("Song deleted successfully!\n");
}

// Display entire playlist
void displayPlaylist() {
    if(head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    struct Song* temp = head;
    int count = 1;
    printf("\n--- Your Playlist ---\n");
    while(temp != NULL) {
        printf("%d. %s - %s\n", count, temp->title, temp->artist);
        temp = temp->next;
        count++;
    }
}

// Play next song
void playNext() {
    if(current == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    if(current->next != NULL)
        current = current->next;
    printf("Now Playing: %s - %s\n", current->title, current->artist);
    addToHistory(current);
}

// Play previous song
void playPrevious() {
    if(current == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    if(current->prev != NULL)
        current = current->prev;
    printf("Now Playing: %s - %s\n", current->title, current->artist);
    addToHistory(current);
}

// Add song to playback history
void addToHistory(struct Song* song) {
    struct History* newHist = (struct History*)malloc(sizeof(struct History));
    strcpy(newHist->title, song->title);
    strcpy(newHist->artist, song->artist);
    newHist->next = NULL;
    newHist->prev = histTail;

    if(histTail != NULL)
        histTail->next = newHist;
    else
        histHead = newHist;

    histTail = newHist;
}

// Display playback history
void displayHistory() {
    if(histHead == NULL) {
        printf("No songs played yet.\n");
        return;
    }

    struct History* temp = histHead;
    int count = 1;
    printf("\n--- Playback History ---\n");
    while(temp != NULL) {
        printf("%d. %s - %s\n", count, temp->title, temp->artist);
        temp = temp->next;
        count++;
    }
}

// Shuffle play (random song)
void shufflePlay() {
    if(head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    // Count total songs
    int count = 0;
    struct Song* temp = head;
    while(temp != NULL) {
        count++;
        temp = temp->next;
    }

    // Generate random position
    srand(time(NULL));
    int r = rand() % count;

    temp = head;
    for(int i = 0; i < r; i++)
        temp = temp->next;

    current = temp;
    printf("Shuffle Playing: %s - %s\n", current->title, current->artist);
    addToHistory(current);
}

// -------------------- Main Menu --------------------

void menu() {
    int choice;
    while(1) {
        printf("\n--- Music Playlist Manager ---\n");
        printf("1. Add Song\n");
        printf("2. Delete Song\n");
        printf("3. Display Playlist\n");
        printf("4. Play Next\n");
        printf("5. Play Previous\n");
        printf("6. Show Playback History\n");
        printf("7. Shuffle Play\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addSong(); break;
            case 2: deleteSong(); break;
            case 3: displayPlaylist(); break;
            case 4: playNext(); break;
            case 5: playPrevious(); break;
            case 6: displayHistory(); break;
            case 7: shufflePlay(); break;
            case 8: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// -------------------- Main Function --------------------

int main() {
    menu();
    return 0;
}

