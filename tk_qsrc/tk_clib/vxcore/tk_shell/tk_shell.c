int TKSH_InitCmds(void);

#include "tk_shell_chksane.c"

static int tksh_sanityprobe=678;

void *knl_gbrptrs[256];
void *knl_baseptrs[256];

void __init_getprocstub();

int main(int argc, char *argv[])
{
	TKPE_TaskInfo *task;
	char *ars[3];
	char tb_cwd[256];
	char tbuf[256];

	if(tksh_sanityprobe!=678)
		{ __debugbreak(); }

	tk_shell_chksane();

	if(tksh_sanityprobe!=678)
		{ __debugbreak(); }

	tk_con_reset();

	if(tksh_sanityprobe!=678)
		{ __debugbreak(); }
	
	tk_printf("TKSH 0\n");

	task=TK_AllocNewTask();

	task->imggbrptrs=knl_gbrptrs;
	knl_gbrptrs[0]=__arch_gbr;
	*(void **)(knl_gbrptrs[0])=knl_gbrptrs;

	task->imgbaseptrs=knl_baseptrs;

	TK_SetCurrentTask(task);

	__init_getprocstub();		//setup for loaded modules

	tk_printf("TKSH 0, Init Syscall Task\n");
	TK_SpawnSyscallTask(task);

	if(tksh_sanityprobe!=678)
		{ __debugbreak(); }
	
	TKSH_InitCmds();

	TKRA_RegisterHalGetContext();

	tk_printf("TKSH 1\n");

	strcpy(tb_cwd, "/");
	TK_Env_SetCwd(tb_cwd);

//	TK_Env_SetLibPath("/usr/lib:/usr/lib/rv64");

	tk_printf("TKSH 2\n");
//	TKSH_TryLoad("autoexec.pf", NULL);

//	tk_printf("TKSH 3\n");

	ars[0]="autoexec";
	ars[1]=NULL;
//	TKSH_TryLoad_ext("autoexec", NULL);
//	TKSH_TryLoad_ext("/boot/autoexec", NULL);
//	TKSH_TryLoad_ext("autoexec", ars);

	tk_vfile_init();
	TK_Env_SetCwd("/boot");
	TK_Env_SetLibPath("/usr/lib:/usr/lib/rv64");

	TK_TryLoadModule(task, "/boot/tkshdll.dll", 1);

	tk_printf("TKSH 4\n");

	TK_SpawnShellTask(task, 0);

	while(1)
	{
		TK_YieldCurrentThread();
	}

#if 0
	while(1)
	{
		TK_Env_GetCwd(tb_cwd, 256);
//		tk_con_chkreset();
		tk_puts(tb_cwd);
		tk_puts("$ ");
//		tk_puts("$  \b");
		tk_gets(tbuf);
		TKSH_ExecCmd(tbuf);
		
		while(TKSH_IsCmdEntryMode())
		{
			tk_gets(tbuf);
			TKSH_ExecCmdEntry(tbuf);
		}
	}

	puts("Loop Terminate\n");
#endif
}
