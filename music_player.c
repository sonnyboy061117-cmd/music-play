#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

// 歌曲信息结构体
typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

// 链表节点（用于存储歌曲列表）
typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

// 队列节点（用于播放队列）
typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

// 栈节点（用于播放历史）
typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct Stack {
    StackNode *top;
    int size;
} Stack;

// 读取一行输入，并移除末尾换行符
int readLine(char *buffer, size_t size) {
    char *newline;
    int ch;

    if (buffer == NULL || size < 2) {
        return 0;
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    newline = strchr(buffer, '\n');
    if (newline != NULL) {
        *newline = '\0';
    } else {
        // 丢弃超出数组长度的内容，避免影响下一次输入
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

// 读取菜单选项，避免非法字符导致输入循环失效
int readChoice(int *choice) {
    char line[64];
    char *end;
    long value;

    if (choice == NULL || !readLine(line, sizeof(line))) {
        return 0;
    }

    value = strtol(line, &end, 10);
    while (*end == ' ' || *end == '\t') {
        end++;
    }
    if (end == line || *end != '\0' || value < INT_MIN || value > INT_MAX) {
        printf("输入无效，请输入菜单编号！\n");
        *choice = -1;
        return 1;
    }

    *choice = (int)value;
    return 1;
}

// 创建链表节点
ListNode *createListNode(Song song) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    node->song = song;
    node->next = NULL;
    return node;
}

// 在链表末尾添加歌曲
void addSongToList(ListNode **head, Song song) {
    ListNode *newNode;
    ListNode *current;

    if (head == NULL) {
        return;
    }

    newNode = createListNode(song);
    if (newNode == NULL) {
        return;
    }

    if (*head == NULL) {
        *head = newNode;
    } else {
        current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

// 根据名称查找歌曲
ListNode *findSongInList(ListNode *head, const char *name) {
    ListNode *current = head;

    if (name == NULL) {
        return NULL;
    }

    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// 根据名称删除歌曲，返回 0 表示失败，返回 1 表示成功
int deleteSongFromList(ListNode **head, const char *name) {
    ListNode *current;
    ListNode *prev = NULL;

    if (head == NULL || name == NULL) {
        return 0;
    }
    if (*head == NULL) {
        printf("歌曲列表为空！\n");
        return 0;
    }

    current = *head;
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

// 显示所有歌曲
void displayAllSongs(const ListNode *head) {
    const ListNode *current;
    int index = 1;

    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = head;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("==============================\n\n");
}

// 修改歌曲信息，直接回车保持原值
int modifySongInList(ListNode *head, const char *name) {
    ListNode *node = findSongInList(head, name);
    char newName[MAX_NAME_LEN];
    char newArtist[MAX_ARTIST_LEN];
    char newAlbum[MAX_ALBUM_LEN];

    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息：\n");

    printf("新名称（直接回车保持原值）：");
    if (!readLine(newName, sizeof(newName))) {
        return 0;
    }
    printf("新歌手（直接回车保持原值）：");
    if (!readLine(newArtist, sizeof(newArtist))) {
        return 0;
    }
    printf("新专辑（直接回车保持原值）：");
    if (!readLine(newAlbum, sizeof(newAlbum))) {
        return 0;
    }

    if (strlen(newName) > 0) {
        strcpy(node->song.name, newName);
    }
    if (strlen(newArtist) > 0) {
        strcpy(node->song.artist, newArtist);
    }
    if (strlen(newAlbum) > 0) {
        strcpy(node->song.album, newAlbum);
    }

    printf("修改成功！\n");
    return 1;
}

// 按名称进行冒泡排序，只交换节点中的歌曲数据
void sortSongsByName(ListNode **head) {
    ListNode *ptr1;
    ListNode *lptr = NULL;
    int swapped;

    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        return;
    }

    do {
        swapped = 0;
        ptr1 = *head;

        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

// 获取链表长度
int getListLength(const ListNode *head) {
    const ListNode *current = head;
    int count = 0;

    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// 从歌曲列表中随机选择一首歌曲
ListNode *getRandomSong(ListNode *head) {
    ListNode *current = head;
    int length = getListLength(head);
    int randomIndex;
    int i;

    if (length == 0) {
        return NULL;
    }

    randomIndex = rand() % length;
    for (i = 0; i < randomIndex; i++) {
        current = current->next;
    }
    return current;
}

// 释放歌曲链表
void clearSongList(ListNode **head) {
    ListNode *current;
    ListNode *temp;

    if (head == NULL) {
        return;
    }

    current = *head;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    *head = NULL;
}

// 初始化队列
void initQueue(Queue *queue) {
    if (queue == NULL) {
        return;
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

// 入队（添加歌曲到播放队列）
void enqueue(Queue *queue, Song song) {
    QueueNode *newNode;

    if (queue == NULL) {
        return;
    }

    newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

// 出队（播放下一首）
int dequeue(Queue *queue, Song *song) {
    QueueNode *temp;

    if (queue == NULL || song == NULL) {
        return 0;
    }
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    temp = queue->front;
    *song = temp->song;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

// 显示播放队列
void displayQueue(const Queue *queue) {
    const QueueNode *current;
    int index = 1;

    if (queue == NULL || queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("==============================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

// 清空队列
void clearQueue(Queue *queue) {
    QueueNode *temp;

    if (queue == NULL) {
        return;
    }

    while (queue->front != NULL) {
        temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    queue->rear = NULL;
    queue->size = 0;
}

// 使用 Fisher-Yates 算法随机打乱播放队列
void shuffleQueue(Queue *queue) {
    QueueNode *current;
    Song *songs;
    int size;
    int i;

    if (queue == NULL || queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song *)malloc((size_t)size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    current = queue->front;
    for (i = 0; i < size; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    for (i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Song temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    // 节点和连接关系保持不变，仅重新写入打乱后的歌曲
    current = queue->front;
    for (i = 0; i < size; i++) {
        current->song = songs[i];
        current = current->next;
    }

    free(songs);
    printf("播放队列已随机打乱！\n");
}

// 初始化栈
void initStack(Stack *stack) {
    if (stack == NULL) {
        return;
    }
    stack->top = NULL;
    stack->size = 0;
}

// 入栈（记录播放历史）
void push(Stack *stack, Song song) {
    StackNode *newNode;

    if (stack == NULL) {
        return;
    }

    newNode = (StackNode *)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

// 出栈（取出最近播放的歌曲）
int pop(Stack *stack, Song *song) {
    StackNode *temp;

    if (stack == NULL || song == NULL) {
        return 0;
    }
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return 1;
}

// 显示播放历史，不删除栈中元素
void displayStack(const Stack *stack) {
    const StackNode *current;
    int index = 1;

    if (stack == NULL || stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("==============================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

// 清空栈
void clearStack(Stack *stack) {
    StackNode *temp;

    if (stack == NULL) {
        return;
    }

    while (stack->top != NULL) {
        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
    stack->size = 0;
}

// 输入歌曲信息
Song inputSong(void) {
    Song song = {"", "", ""};

    printf("请输入歌曲名称：");
    readLine(song.name, sizeof(song.name));
    printf("请输入歌手：");
    readLine(song.artist, sizeof(song.artist));
    printf("请输入专辑：");
    readLine(song.album, sizeof(song.album));

    return song;
}

void showMainMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("==============================\n");
    printf("请选择操作：");
}

void showSongMenu(void) {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("==============================\n");
    printf("请选择操作：");
}

void showQueueMenu(void) {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("==============================\n");
    printf("请选择操作：");
}

// 模拟歌曲播放，并将歌曲加入播放历史
void playSong(Song song, Stack *playHistory) {
    printf("\n正在播放：\n");
    printf("  名称：%s\n", song.name);
    printf("  歌手：%s\n", song.artist);
    printf("  专辑：%s\n", song.album);
    printf("播放完成！\n");
    push(playHistory, song);
}

int main(void) {
    ListNode *songList = NULL;
    Queue playQueue;
    Stack playHistory;
    int choice;
    int subChoice;
    char name[MAX_NAME_LEN];
    Song song;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));

    printf("欢迎使用音乐播放器！\n");

    while (1) {
        showMainMenu();
        if (!readChoice(&choice)) {
            choice = 0;
        }

        switch (choice) {
        case 1:
            while (1) {
                showSongMenu();
                if (!readChoice(&subChoice)) {
                    subChoice = 0;
                }

                if (subChoice == 0) {
                    break;
                }

                switch (subChoice) {
                case 1:
                    song = inputSong();
                    addSongToList(&songList, song);
                    break;
                case 2:
                    printf("请输入要删除的歌曲名称：");
                    if (readLine(name, sizeof(name))) {
                        deleteSongFromList(&songList, name);
                    }
                    break;
                case 3:
                    printf("请输入要修改的歌曲名称：");
                    if (readLine(name, sizeof(name))) {
                        modifySongInList(songList, name);
                    }
                    break;
                case 4:
                    printf("请输入要查询的歌曲名称：");
                    if (readLine(name, sizeof(name))) {
                        ListNode *found = findSongInList(songList, name);
                        if (found != NULL) {
                            printf("\n找到歌曲：\n");
                            printf("  名称：%s\n", found->song.name);
                            printf("  歌手：%s\n", found->song.artist);
                            printf("  专辑：%s\n", found->song.album);
                        } else {
                            printf("未找到歌曲 \"%s\"！\n", name);
                        }
                    }
                    break;
                case 5:
                    displayAllSongs(songList);
                    break;
                case 6:
                    sortSongsByName(&songList);
                    break;
                default:
                    printf("无效的选择，请重新输入！\n");
                }
            }
            break;

        case 2:
            while (1) {
                showQueueMenu();
                if (!readChoice(&subChoice)) {
                    subChoice = 0;
                }

                if (subChoice == 0) {
                    break;
                }

                switch (subChoice) {
                case 1:
                    printf("请输入要添加到播放队列的歌曲名称：");
                    if (readLine(name, sizeof(name))) {
                        ListNode *found = findSongInList(songList, name);
                        if (found != NULL) {
                            enqueue(&playQueue, found->song);
                        } else {
                            printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
                        }
                    }
                    break;
                case 2:
                    displayQueue(&playQueue);
                    break;
                case 3:
                    clearQueue(&playQueue);
                    printf("播放队列已清空！\n");
                    break;
                case 4:
                    shuffleQueue(&playQueue);
                    break;
                default:
                    printf("无效的选择，请重新输入！\n");
                }
            }
            break;

        case 3:
            displayStack(&playHistory);
            break;

        case 4:
            if (dequeue(&playQueue, &song)) {
                playSong(song, &playHistory);
            }
            break;

        case 5: {
            ListNode *randomSong = getRandomSong(songList);
            if (randomSong == NULL) {
                printf("歌曲列表为空，无法随机播放！\n");
            } else {
                playSong(randomSong->song, &playHistory);
            }
            break;
        }

        case 0:
            printf("感谢使用，再见！\n");
            clearSongList(&songList);
            clearQueue(&playQueue);
            clearStack(&playHistory);
            return 0;

        default:
            printf("无效的选择，请重新输入！\n");
        }
    }
}
