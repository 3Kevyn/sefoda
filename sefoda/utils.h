#pragma once
#include <Windows.h>
#include <thread>
#include <string>


// Funções
bool CheckBattle(HWND hwnd);
bool CheckIfTarget(HWND hwnd);
void CheckBattleAndTarget(HWND hwnd);
void pressKey(HWND hwnd, int key);
void FullHit(HWND hwnd);
bool CheckChatOpen(HWND hwnd);
void PrintScreen(HWND hwnd);
void AutoAtaque(HWND hwnd);
void AutoPesca(HWND hwnd);
void AutoKSAway(HWND hwnd);
void MansionAway(HWND hwnd);
void KsEmArea(HWND hwnd);
void AtaqueSempre(HWND hwnd);
void Stack(HWND hwnd);
void AutoTarget(HWND hwnd);
void Leavanny(HWND hwnd);


extern std::thread threadAutoKS, threadAutoPesca, threadAutoAtaque, threadAutoStack, threadAutoMansion, threadAutoKSEmArea, threadAutoTarget, threadLeavanny;

extern bool runningAutoKS;
extern bool runningAutoPesca;
extern bool runningAutoAtaque;
extern bool runningAutoKSEmArea;
extern bool runningAutoStack;
extern bool runningAutoMansion;
extern bool runningAutoTarget;
extern bool runningLeavanny;


extern int MinKSArea;
extern int SegKSArea;
extern int MiliKSArea;
extern HWND hEditDelayKSArea;

extern std::wstring gCmdOutput;