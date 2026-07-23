#pragma once
#ifndef PROGRAM_CONFIG_H
#define PROGRAM_CONFIG_H

#include <limits.h>

#define VERSION_NUM "1.0.0"
#define VERSION_EDITION_ZH "怀旧开源版"
#define VERSION_EDITION_EN "Nostalgia Open Source Edition"

#define PROGRAM_ACRONYM "ESQP"
#define PROGRAM_FULL_NAME "Experiment Schedule Query Program"

#define DATA_DIR "data"
#define DATA_FILE_EXPERIMENTS DATA_DIR "/experiments.txt"
#define DATA_FILE_STUDENTS DATA_DIR "/students.txt"
#define DATA_FILE_SCHEDULE DATA_DIR "/schedule.txt"
#define DATA_FILE_HOLIDAYS DATA_DIR "/holidays.txt"

extern char g_path_experiments[1024];
extern char g_path_students[1024];
extern char g_path_schedule[1024];
extern char g_path_holidays[1024];

#define EXPORT_HTML_FILE_NAME_FMT "ESQP_Memory_Album_Group_%d.html"

#define AUTHOR_STU_NAME "同学1"

#define DEFAULT_BASE 10
#define INT_MAX_DIGITS 10

#define MAX_INPUT_LEN 152
#define MAX_STR_LEN_FOR_LEVENSHTEIN 17
#define MAX_STR_LEN 11
#if MAX_STR_LEN > MAX_INPUT_LEN || MAX_INPUT_LEN > INT_MAX
#error Invalid config: MAX_STR_LEN must be <= MAX_INPUT_LEN, and MAX_INPUT_LEN must be <= INT_MAX.
#endif

#define EXIT_CODE_NORMAL 0
#define EXIT_CODE_ERR 1
#define EXIT_CODE_SIGINT 130

#define NO_CONTENT ""
#define SPACE " "

#define PROMPT_LOADING \
	"正在收录我们一整个学期的光学碎片。那些反复校准光路，和搭档并肩期待光斑降临的周五傍晚，都在逐一整理。请稍候..."

#define PROMPT_WELCOME \
	"欢迎重返光学实验排班的回忆珍藏簿！\n"\
	"\n"\
	"实验安排查询程序 (" PROGRAM_FULL_NAME ", " PROGRAM_ACRONYM ")\n"\
	"版本：%s（" VERSION_EDITION_ZH " / " VERSION_EDITION_EN "）\n"\
	"追光人的专属小工具 · 致我们无数个等候干涉衍射偏振光斑的浪漫光学午后\n"\
	"\n"\
	"从初识几何光学的基础实验，到复杂的傅里叶透镜、声光电光效应与磁致旋光实验，\n"\
	"拧动的每一下旋钮、更换的每一个光学元件、记录数据的每一张实验报告纸，都被妥善收纳于此。\n"\
	"光学实验到此落幕，但我们一同追 “光” 的日子，永远不会褪色。\n"

#define PROMPT_BEFORE_INPUT \
	"\n你可以输入自己的姓名或是所属小组编号，完整重温属于你的一整段光学求学旅程；\n"\
	"输入数字 0 即可合上这本回忆簿、暂时与这段追光岁月告别；\n"\
	"直接按下回车键，便能翻阅写给全班同学的结课寄语与免责声明。\n"

#define PROMPT_INPUT_NEED_NOT_EXPORT \
	"\n"\
	"写下你的名字或小组编号，翻开独属于你的实验往事："

#define PROMPT_INPUT_NEED_EXPORT \
	"\n"\
	"导出文件，将记忆永久留存；也可写下你的名字或小组编号，翻开独属于你的实验往事。\n"\
	"请在此输入："

#define PROMPT_INCONSISTENT_EXP_NUM \
	"\n"\
	"%s：至此，%s的全部光学实验旅程已完整呈现。\n"\
	"\n"\
	"一段细碎温柔小记：实验讲义标注的序号与班级总排班表存在细微差别。\n"\
	"还记得当初我们反复对照两张表格、互相核对组别实验的模样吗，那些细碎的小事，如今想来格外珍贵。\n"

#define INPUT_VIEW_DISCLAIMER -1
#define INPUT_NORMAL_EXIT 0

#define DISCLAIMER \
	"\n"\
	"【致全体光学实验同窗の结课寄语】\n"\
	"当你读到这段文字，意味着我们一学期的大学物理实验（光学）课程，已经圆满画上句点。\n"\
	"回首这段日子，我们在实验室的长桌前，使用一台台干涉仪、偏振片与激光源，\n"\
	"为一条清晰的条纹反复调整支架，为一组标准数据互相讨论、分工记录，\n"\
	"实验室的激光与白光源，成为那段时光里最温暖的底色。\n"\
	"这个小工具从最初漏洞百出的初代版本，一步步迭代完善至今，\n"\
	"如今特意制作这份怀旧开源纪念版，不再仅仅是一个查询工具，而是收纳我们所有实验日常的时光相册。\n"\
	"\n"\
	"【化名声明】\n"\
	"本程序示例数据中的学生姓名（如“同学1”“同学2”等）均为化名，与任何真实个人无关。\n"\
	"如需用于实际教学场景，请自行替换 data/students.txt 中的内容。\n"\
	"\n"\
	"【数据说明】\n"\
	"早期版本将实验、学生与排班数据硬编码在源代码中，以便同学只需双击 exe 即可使用。\n"\
	"开源版本改为从 data/ 目录读取数据文件；程序会自动在可执行文件所在目录查找该文件夹，也可通过 --data-dir 指定。\n"\
	"\n"\
	"【免责声明】\n"\
	"本程序旨在帮助周五下午光学实验课的同学快速便捷地查询实验安排。\n"\
	"本程序以及其中与学生或实验等相关的所有信息，均仅供实验安排查询学习使用，请勿将本程序用于商业用途或非法活动。\n"\
	"\n"\
	"光路有尽头，但我们追光的脚步永不停歇。很高兴能和大家一起走完一学期光学实验。\n"\
	"愿我们往后的学习与生活，永远明亮顺遂！\n"\
	"\n"\
	"制作人：项目作者\n"

#define PROMPT_COUNTDOWN_EXITING \
	"\r程序将在%d秒后退出..."

#define PROMPT_DEFAULT_COUNTDOWN_EXITING \
	"\r倒计时结束，即将妥善封存所有关于光斑、透镜与搭档的温柔回忆..."

#define PROMPT_EXITED_SAFELY \
	"\r再见，光学实验！"

#define PROMPT_EXIT_SIGINT \
	"若此刻想提前离开也完全无妨，我们一同走过的光学实验时光早已完整留存，随时可以再次翻开重温。\n"

#define PROMPT_STUDENT_NOT_FOUND		"输入失败！查无此学生。\n"
#define PROMPT_GROUP_NUM_INVALID		"输入失败！组号介于1~%d之间。\n"
#define PROMPT_INPUT_TOO_LONG			"提示：输入内容过长。请输入一个有效的学生姓名（不超过%d个汉字），或者输入组号1~%d。\n"
#define PROMPT_INPUT_HAS_NON_PRINTABLES	"提示：请勿输入控制字符。\n"
#define PROMPT_INPUT_ONLY_SPACES		"输入失败！请勿仅输入空格。\n"
#define PROMPT_REINPUT					"\n请重新输入："

#define PROMPT_HOLIDAY_WEEK "第%d周%s | \x1B[3m%s\x1B[0m\n"

#define DIVIDING_LINE \
	"=================================================================================="

#endif	// PROGRAM_CONFIG_H
