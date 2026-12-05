#ifndef GUARD_PLATFORM_DEBUG_TOOLS_H
#define GUARD_PLATFORM_DEBUG_TOOLS_H

#ifdef BOTIS_DEBUG_TOOLS
void DebugLogInit(void);
void DebugLog(const char *fmt, ...);
void DebugDumpSnapshot(void);
unsigned char DebugGetSeasonOffset(void);
#else
#define DebugLogInit() ((void)0)
#define DebugLog(...) ((void)0)
#define DebugDumpSnapshot() ((void)0)
#define DebugGetSeasonOffset() 0
#endif

#endif // GUARD_PLATFORM_DEBUG_TOOLS_H
