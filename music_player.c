/*
 * C 版本 - 音乐播放器
 * 对应文档《C版本-音乐播放器实现步骤》全部阶段：
 *   第一阶段：项目基础搭建
 *   第二阶段：数据结构定义
 *   第三阶段：链表操作实现（歌曲列表管理）
 *   第四阶段：队列操作实现（播放队列）
 *   第五阶段：栈操作实现（播放历史）
 *   第六阶段：辅助功能实现
 *   第七阶段：菜单系统实现
 *   第八阶段：主程序整合
 *   第九阶段：测试和调试（见 README.md）
 *
 * 编译：gcc -std=c11 -Wall -Wextra -O2 music_player.c -o music_player
 */

/* ========== 第一阶段 步骤1.2：添加必要的头文件 ========== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* ========== 第一阶段 步骤1.3：定义常量 ========== */
#define MAX_TITLE   64
#define MAX_ARTIST  64
#define MAX_ALBUM   64
#define MAX_LINE    128
#define MENU_EXIT   0

/* ========== 第二阶段 步骤2.1：定义歌曲信息结构体 ========== */
typedef struct {
    int  id;                       /* 歌曲编号，由 addSong 自动分配 */
    char title[MAX_TITLE];         /* 歌名 */
    char artist[MAX_ARTIST];       /* 歌手 */
    char album[MAX_ALBUM];         /* 专辑 */
    int  duration;                 /* 时长（秒） */
} SongInfo;

/* ========== 第二阶段 步骤2.2：定义链表节点结构体 ========== */
typedef struct SongNode {
    SongInfo info;
    struct SongNode *next;
} SongNode;

/* ========== 第二阶段 步骤2.3：定义队列节点和队列结构体 ========== */
typedef struct QueueNode {
    SongInfo info;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;              /* 队头（出队端） */
    QueueNode *rear;               /* 队尾（入队端） */
    int size;
} Queue;

/* ========== 第二阶段 步骤2.4：定义栈节点和栈结构体 ========== */
typedef struct StackNode {
    SongInfo info;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;                /* 栈顶 */
    int size;
} Stack;

/* ========== 第六阶段 步骤6.1：实现输入歌曲信息函数 ========== */
static void trimNewline(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static int readLine(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    trimNewline(buf);
    return 1;
}

static int readInt(const char *prompt, int *out)
{
    char buf[MAX_LINE];
    char *end = NULL;
    long v;

    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    v = strtol(buf, &end, 10);
    if (end == buf) {
        return 0;
    }
    *out = (int)v;
    return 1;
}

static int inputSongInfo(SongInfo *info)
{
    int duration = 0;

    memset(info, 0, sizeof(*info));
    if (!readLine("歌名: ", info->title, sizeof(info->title))) return 0;
    if (!readLine("歌手: ", info->artist, sizeof(info->artist))) return 0;
    if (!readLine("专辑: ", info->album, sizeof(info->album))) return 0;

    while (1) {
        if (!readInt("时长(秒, 正整数): ", &duration)) {
            printf("输入无效，请重新输入。\n");
            continue;
        }
        if (duration > 0) break;
        printf("时长必须大于 0。\n");
    }
    info->duration = duration;
    return 1;
}

static void printSong(const SongInfo *info)
{
    printf("%4d  | %-20s | %-16s | %-16s | %3d:%02d\n",
           info->id, info->title, info->artist, info->album,
           info->duration / 60, info->duration % 60);
}

static void printSongHeader(void)
{
    printf("------------------------------------------------------------------------\n");
    printf("%4s  | %-20s | %-16s | %-16s | %s\n",
           "编号", "歌名", "歌手", "专辑", "时长");
    printf("------------------------------------------------------------------------\n");
}

/* ========== 第三阶段 步骤3.1：实现创建链表节点函数 ========== */
static SongNode *createSongNode(SongInfo info)
{
    SongNode *node = (SongNode *)malloc(sizeof(SongNode));
    if (node == NULL) {
        fprintf(stderr, "内存分配失败！\n");
        return NULL;
    }
    node->info = info;
    node->next = NULL;
    return node;
}

/* ========== 第三阶段 步骤3.2：实现添加歌曲到链表函数 ========== */
static int addSong(SongNode **head, SongInfo info)
{
    static int nextId = 1;         /* 编号自动递增，避免重复 */
    SongNode *node;
    SongNode *cur;

    if (head == NULL) return 0;
    info.id = nextId++;

    node = createSongNode(info);
    if (node == NULL) {
        nextId--;
        return 0;
    }

    if (*head == NULL) {
        *head = node;
    } else {
        cur = *head;
        while (cur->next != NULL) cur = cur->next;
        cur->next = node;
    }
    printf("已添加歌曲：%s（编号 %d）\n", info.title, info.id);
    return 1;
}

/* ========== 第三阶段 步骤3.3：实现查找歌曲函数 ========== */
static SongNode *findSong(SongNode *head, const char *title)
{
    SongNode *cur;
    if (title == NULL) return NULL;
    for (cur = head; cur != NULL; cur = cur->next) {
        if (strcmp(cur->info.title, title) == 0) return cur;
    }
    return NULL;
}

/* ========== 第三阶段 步骤3.4：实现删除歌曲函数 ========== */
static int deleteSong(SongNode **head, const char *title)
{
    SongNode *cur;
    SongNode *prev = NULL;

    if (head == NULL || *head == NULL) return 0;
    for (cur = *head; cur != NULL; prev = cur, cur = cur->next) {
        if (strcmp(cur->info.title, title) == 0) {
            if (prev == NULL) *head = cur->next;
            else prev->next = cur->next;
            free(cur);
            printf("已删除歌曲：%s\n", title);
            return 1;
        }
    }
    return 0;
}

/* ========== 第三阶段 步骤3.5：实现显示所有歌曲函数 ========== */
static void displayAllSongs(SongNode *head)
{
    SongNode *cur;
    int count = 0;

    if (head == NULL) {
        printf("歌曲库为空，请先添加歌曲。\n");
        return;
    }
    printSongHeader();
    for (cur = head; cur != NULL; cur = cur->next) {
        printSong(&cur->info);
        count++;
    }
    printf("------------------------------------------------------------------------\n");
    printf("共 %d 首歌曲\n", count);
}

/* ========== 第三阶段 步骤3.6：实现修改歌曲信息函数 ========== */
static int modifySong(SongNode *head, const char *title)
{
    SongNode *target = findSong(head, title);
    SongInfo newInfo;
    int id;

    if (target == NULL) {
        printf("未找到歌曲：%s\n", title);
        return 0;
    }
    printf("请输入歌曲 %s 的新信息：\n", title);
    if (!inputSongInfo(&newInfo)) return 0;
    id = target->info.id;           /* 编号保持不变 */
    target->info = newInfo;
    target->info.id = id;
    printf("修改成功。\n");
    return 1;
}

/* ========== 第三阶段 步骤3.7：实现排序函数（按歌名字典序） ========== */
static void sortSongs(SongNode *head)
{
    SongNode *i;
    SongNode *j;

    if (head == NULL || head->next == NULL) return;
    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (strcmp(i->info.title, j->info.title) > 0) {
                SongInfo tmp = i->info;
                i->info = j->info;
                j->info = tmp;
            }
        }
    }
    printf("已按歌名升序排序。\n");
}

static void freeSongList(SongNode **head)
{
    SongNode *cur;
    SongNode *next;
    if (head == NULL) return;
    cur = *head;
    while (cur != NULL) {
        next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

/* ========== 第四阶段 步骤4.1：实现队列初始化函数 ========== */
static void initQueue(Queue *q)
{
    if (q == NULL) return;
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

/* ========== 第四阶段 步骤4.2：实现入队函数 ========== */
static int enqueue(Queue *q, SongInfo info)
{
    QueueNode *node;

    if (q == NULL) return 0;
    node = (QueueNode *)malloc(sizeof(QueueNode));
    if (node == NULL) {
        fprintf(stderr, "内存分配失败！\n");
        return 0;
    }
    node->info = info;
    node->next = NULL;

    if (q->rear == NULL) {
        q->front = node;
        q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
    q->size++;
    return 1;
}

/* ========== 第四阶段 步骤4.3：实现出队函数 ========== */
static int dequeue(Queue *q, SongInfo *out)
{
    QueueNode *node;

    if (q == NULL || q->front == NULL) return 0;
    node = q->front;
    if (out != NULL) *out = node->info;

    q->front = node->next;
    if (q->front == NULL) q->rear = NULL;
    free(node);
    q->size--;
    return 1;
}

/* ========== 第四阶段 步骤4.4：实现显示队列函数 ========== */
static void displayQueue(const Queue *q)
{
    QueueNode *cur;
    int i = 1;

    if (q == NULL || q->front == NULL) {
        printf("播放队列为空。\n");
        return;
    }
    printf("播放队列（共 %d 首，从下一首开始）：\n", q->size);
    for (cur = q->front; cur != NULL; cur = cur->next, i++) {
        printf("  %2d. %s - %s\n", i, cur->info.title, cur->info.artist);
    }
}

/* ========== 第四阶段 步骤4.5：实现清空队列函数 ========== */
static void clearQueue(Queue *q)
{
    SongInfo dummy;
    if (q == NULL) return;
    while (dequeue(q, &dummy)) { /* 逐个释放节点 */ }
}

/* ========== 第五阶段 步骤5.1：实现栈初始化函数 ========== */
static void initStack(Stack *s)
{
    if (s == NULL) return;
    s->top = NULL;
    s->size = 0;
}

/* ========== 第五阶段 步骤5.2：实现入栈函数 ========== */
static int push(Stack *s, SongInfo info)
{
    StackNode *node;

    if (s == NULL) return 0;
    node = (StackNode *)malloc(sizeof(StackNode));
    if (node == NULL) {
        fprintf(stderr, "内存分配失败！\n");
        return 0;
    }
    node->info = info;
    node->next = s->top;
    s->top = node;
    s->size++;
    return 1;
}

/* ========== 第五阶段 步骤5.3：实现出栈函数 ========== */
static int pop(Stack *s, SongInfo *out)
{
    StackNode *node;

    if (s == NULL || s->top == NULL) return 0;
    node = s->top;
    if (out != NULL) *out = node->info;

    s->top = node->next;
    free(node);
    s->size--;
    return 1;
}

/* ========== 第五阶段 步骤5.4：实现显示栈函数（不删除元素） ========== */
static void displayStack(const Stack *s)
{
    StackNode *cur;
    int i = 1;

    if (s == NULL || s->top == NULL) {
        printf("播放历史为空。\n");
        return;
    }
    printf("播放历史（共 %d 首，最近播放在前）：\n", s->size);
    for (cur = s->top; cur != NULL; cur = cur->next, i++) {
        printf("  %2d. %s - %s\n", i, cur->info.title, cur->info.artist);
    }
}

/* ========== 第五阶段 步骤5.5：实现清空栈函数 ========== */
static void clearStack(Stack *s)
{
    SongInfo dummy;
    if (s == NULL) return;
    while (pop(s, &dummy)) { /* 逐个释放节点 */ }
}

/* ========== 第六阶段 步骤6.2：实现获取链表长度函数 ========== */
static int getLength(SongNode *head)
{
    int n = 0;
    SongNode *cur;
    for (cur = head; cur != NULL; cur = cur->next) n++;
    return n;
}

/* ========== 第六阶段 步骤6.3：实现随机选择歌曲函数 ========== */
static int pickRandomSong(SongNode *head, SongInfo *out)
{
    int n = getLength(head);
    int target;
    int i = 0;
    SongNode *cur;

    if (n == 0 || out == NULL) return 0;
    target = rand() % n;
    for (cur = head; cur != NULL; cur = cur->next, i++) {
        if (i == target) {
            *out = cur->info;
            return 1;
        }
    }
    return 0;
}

/* ========== 第七阶段 步骤7.1/7.2：菜单函数 ==========
 * 主菜单在 main() 中动态显示歌曲库、队列和历史的实时数量；
 * 以下为各子菜单的打印函数。
 */

static void printSongMenu(void)
{
    printf("\n---- 歌曲管理 ----\n");
    printf("  1. 添加歌曲\n  2. 删除歌曲\n  3. 查找歌曲\n");
    printf("  4. 修改歌曲\n  5. 显示所有歌曲\n  6. 按歌名排序\n");
    printf("  0. 返回上一级\n请选择: ");
}

static void printPlayMenu(void)
{
    printf("\n---- 播放控制 ----\n");
    printf("  1. 将歌曲加入播放队列\n  2. 播放下一首\n");
    printf("  3. 查看播放队列\n  4. 清空播放队列\n");
    printf("  0. 返回上一级\n请选择: ");
}

static void printHistoryMenu(void)
{
    printf("\n---- 播放历史 ----\n");
    printf("  1. 查看播放历史\n  2. 回退上一首（重新入队）\n");
    printf("  3. 清空播放历史\n  4. 随机播放一首\n");
    printf("  0. 返回上一级\n请选择: ");
}

static void loadSampleSongs(SongNode **head)
{
    SongInfo s;
    memset(&s, 0, sizeof(s));
    strcpy(s.title, "晴天");   strcpy(s.artist, "周杰伦"); strcpy(s.album, "叶惠美"); s.duration = 269; addSong(head, s);
    strcpy(s.title, "平凡之路"); strcpy(s.artist, "朴树");   strcpy(s.album, "猎户星座"); s.duration = 296; addSong(head, s);
    strcpy(s.title, "成都");   strcpy(s.artist, "赵雷");   strcpy(s.album, "无法长大"); s.duration = 331; addSong(head, s);
    printf("示例歌曲载入完成。\n");
}

static void songManagementMenu(SongNode **head)
{
    int choice;
    char title[MAX_TITLE];
    SongInfo info;
    SongNode *found;

    while (1) {
        printSongMenu();
        if (!readInt("", &choice)) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        switch (choice) {
        case 1:
            if (inputSongInfo(&info)) addSong(head, info);
            break;
        case 2:
            if (getLength(*head) == 0) { printf("歌曲库为空。\n"); break; }
            readLine("请输入要删除的歌名: ", title, sizeof(title));
            if (!deleteSong(head, title)) printf("未找到歌曲：%s\n", title);
            break;
        case 3:
            readLine("请输入要查找的歌名: ", title, sizeof(title));
            found = findSong(*head, title);
            if (found == NULL) {
                printf("未找到歌曲：%s\n", title);
            } else {
                printSongHeader();
                printSong(&found->info);
            }
            break;
        case 4:
            readLine("请输入要修改的歌名: ", title, sizeof(title));
            modifySong(*head, title);
            break;
        case 5:
            displayAllSongs(*head);
            break;
        case 6:
            sortSongs(*head);
            break;
        case MENU_EXIT:
            return;
        default:
            printf("无效选择，请重新输入。\n");
            break;
        }
    }
}

static void playbackMenu(SongNode *head, Queue *queue, Stack *history)
{
    int choice;
    char title[MAX_TITLE];
    SongNode *found;
    SongInfo playing;

    while (1) {
        printPlayMenu();
        if (!readInt("", &choice)) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        switch (choice) {
        case 1:
            readLine("请输入要加入队列的歌名: ", title, sizeof(title));
            found = findSong(head, title);
            if (found == NULL) {
                printf("未找到歌曲：%s\n", title);
            } else if (enqueue(queue, found->info)) {
                printf("已加入播放队列：%s\n", title);
            }
            break;
        case 2:
            if (dequeue(queue, &playing)) {
                printf("\n>>> 正在播放：%s - %s (%d:%02d) <<<\n",
                       playing.title, playing.artist,
                       playing.duration / 60, playing.duration % 60);
                push(history, playing);      /* 播放过的歌曲压入历史栈 */
            } else {
                printf("播放队列为空，请先加入歌曲。\n");
            }
            break;
        case 3:
            displayQueue(queue);
            break;
        case 4:
            clearQueue(queue);
            printf("播放队列已清空。\n");
            break;
        case MENU_EXIT:
            return;
        default:
            printf("无效选择，请重新输入。\n");
            break;
        }
    }
}

static void historyMenu(SongNode *head, Queue *queue, Stack *history)
{
    int choice;
    SongInfo last;
    SongInfo randomSong;

    while (1) {
        printHistoryMenu();
        if (!readInt("", &choice)) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        switch (choice) {
        case 1:
            displayStack(history);
            break;
        case 2:
            if (pop(history, &last)) {
                enqueue(queue, last);        /* 回退：重新入队到队尾 */
                printf("已回退：%s - %s，并重新加入播放队列。\n", last.title, last.artist);
            } else {
                printf("没有可回退的播放记录。\n");
            }
            break;
        case 3:
            clearStack(history);
            printf("播放历史已清空。\n");
            break;
        case 4:
            if (pickRandomSong(head, &randomSong)) {
                enqueue(queue, randomSong);
                printf("随机选中并加入队列：%s - %s\n", randomSong.title, randomSong.artist);
                printf("返回“播放控制”选择“播放下一首”即可播放。\n");
            } else {
                printf("歌曲库为空，无法随机选择。\n");
            }
            break;
        case MENU_EXIT:
            return;
        default:
            printf("无效选择，请重新输入。\n");
            break;
        }
    }
}

/* ========== 第八阶段：主程序整合 ========== */
int main(void)
{
    SongNode *library = NULL;
    Queue queue;
    Stack history;
    int choice;
    SongInfo randomSong;

#ifdef _WIN32
    SetConsoleOutputCP(65001);      /* Windows 控制台使用 UTF-8 显示中文 */
#endif
    srand((unsigned int)time(NULL));
    initQueue(&queue);
    initStack(&history);

    printf("欢迎使用 C 版本音乐播放器！\n");

    while (1) {
        printf("\n========== 音乐播放器 ==========\n");
        printf("歌曲库: %d 首 | 播放队列: %d 首 | 播放历史: %d 首\n",
               getLength(library), queue.size, history.size);
        printf("  1. 歌曲管理\n  2. 播放控制\n  3. 播放历史\n");
        printf("  4. 随机加入播放队列\n  5. 载入示例歌曲\n");
        printf("  0. 退出程序\n请选择: ");

        if (!readInt("", &choice)) {
            printf("输入无效，请输入数字。\n");
            continue;
        }

        switch (choice) {
        case 1:
            songManagementMenu(&library);
            break;
        case 2:
            playbackMenu(library, &queue, &history);
            break;
        case 3:
            historyMenu(library, &queue, &history);
            break;
        case 4:
            if (pickRandomSong(library, &randomSong)) {
                enqueue(&queue, randomSong);
                printf("随机选中并加入队列：%s - %s\n", randomSong.title, randomSong.artist);
            } else {
                printf("歌曲库为空，无法随机选择。\n");
            }
            break;
        case 5:
            loadSampleSongs(&library);
            break;
        case MENU_EXIT:
            printf("感谢使用，再见！\n");
            freeSongList(&library);
            clearQueue(&queue);
            clearStack(&history);
            return 0;
        default:
            printf("无效选择，请重新输入。\n");
            break;
        }
    }
}
