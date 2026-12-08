# C 版本音乐播放器

根据飞书文档《C版本-音乐播放器实现步骤》的章节目录完成的完整实现。
程序使用**链表**管理歌曲库、**队列**管理播放顺序、**栈**记录播放历史，采用菜单驱动，全部节点通过动态内存分配创建并在退出时释放。

## 编译与运行

```bash
gcc -std=c11 -Wall -Wextra -O2 music_player.c -o music_player
./music_player
```

Windows（MinGW）下生成的可执行文件为 `music_player.exe`。

## 功能

- 歌曲管理：添加、按歌名查找/删除/修改、显示所有歌曲、按歌名升序排序
- 播放控制：歌曲入队、播放下一首（出队）、查看/清空播放队列
- 播放历史：播放过的歌曲自动入栈，可查看、回退（重新入队）、清空
- 辅助功能：输入校验、获取歌曲数量、随机选歌入队、载入示例歌曲
- 菜单系统：主菜单 + 三个子菜单，循环交互直到主动退出

## 文档步骤 → 代码位置对照

| 文档步骤 | 对应实现 |
| --- | --- |
| 步骤1.2 添加必要的头文件 | 文件头部 `#include` 区 |
| 步骤1.3 定义常量 | `MAX_TITLE`、`MAX_ARTIST`、`MAX_ALBUM`、`MAX_LINE`、`MENU_EXIT` |
| 步骤2.1 歌曲信息结构体 | `SongInfo` |
| 步骤2.2 链表节点结构体 | `SongNode` |
| 步骤2.3 队列节点和队列结构体 | `QueueNode`、`Queue` |
| 步骤2.4 栈节点和栈结构体 | `StackNode`、`Stack` |
| 步骤3.1 创建链表节点 | `createSongNode()` |
| 步骤3.2 添加歌曲到链表 | `addSong()` |
| 步骤3.3 查找歌曲 | `findSong()` |
| 步骤3.4 删除歌曲 | `deleteSong()` |
| 步骤3.5 显示所有歌曲 | `displayAllSongs()` |
| 步骤3.6 修改歌曲信息 | `modifySong()` |
| 步骤3.7 排序函数 | `sortSongs()` |
| 步骤4.1 队列初始化 | `initQueue()` |
| 步骤4.2 入队 | `enqueue()` |
| 步骤4.3 出队 | `dequeue()` |
| 步骤4.4 显示队列 | `displayQueue()` |
| 步骤4.5 清空队列 | `clearQueue()` |
| 步骤5.1 栈初始化 | `initStack()` |
| 步骤5.2 入栈 | `push()` |
| 步骤5.3 出栈 | `pop()` |
| 步骤5.4 显示栈 | `displayStack()` |
| 步骤5.5 清空栈 | `clearStack()` |
| 步骤6.1 输入歌曲信息 | `inputSongInfo()` |
| 步骤6.2 获取链表长度 | `getLength()` |
| 步骤6.3 随机选择歌曲 | `pickRandomSong()` |
| 步骤7.1 主菜单 | `main()` 中的主循环菜单 |
| 步骤7.2 子菜单 | `songManagementMenu()`、`playbackMenu()`、`historyMenu()` |
| 第八阶段 主程序整合 | `main()` |
| 第九阶段 测试和调试 | 见下方测试记录 |

## 第九阶段：测试和调试

已执行：

1. `gcc -std=c11 -Wall -Wextra -O2` 编译：**零警告、零错误**。
2. 冒烟测试流程：载入示例歌曲 → 显示所有歌曲 → 歌曲入队 → 播放下一首 → 查看播放历史 → 退出。
   验证结果：歌曲库 3 首、队列出队后数量正确递减、历史栈正确记录 1 首，程序正常退出。
3. 边界场景已处理：空歌曲库、空队列、空历史、非法菜单输入、无效时长输入、退出时释放全部动态内存。

## 开发规范总结

- 每个结构体、每个函数对应文档中的一个明确步骤，函数名与步骤语义一致，便于逐条检查。
- 所有动态分配的节点都由对应的 `free` / `clear` 函数释放；`main()` 退出前统一清理链表、队列和栈。
- 队列与栈保存 `SongInfo` 的副本，而不是指向链表节点的指针，避免删除歌曲后出现悬空指针。
- 用户输入统一通过 `readLine()` / `readInt()` 读取，避免 `scanf` 残留换行导致菜单跳过。
- 使用 `static` 限定内部函数作用域，减少命名冲突；编译开启 `-Wall -Wextra`。

## Git 提交代码指令

本项目的 GitHub 仓库：https://github.com/jace44-end/c-music-player

首次提交并推送：

```bash
git init
git add music_player.c README.md .gitignore
git commit -m "feat: 完成C版本音乐播放器（链表/队列/栈+菜单系统）"
git remote add origin https://github.com/jace44-end/c-music-player.git
git push -u origin main
```

后续修改提交示例：

```bash
git status
git add .
git commit -m "fix: 修复播放历史回退逻辑"
git push
```
