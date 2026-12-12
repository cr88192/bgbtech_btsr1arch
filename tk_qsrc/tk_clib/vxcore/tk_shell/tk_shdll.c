#include <tk_core.h>

TkDriverProc_t kernelproc;

__declspec(dllexport) int TkSh_DllTest()
{
//	printf("DLL Test\n");
	return(0);
}

__declspec(dllexport)
int TkDriverProc(
	void *sObj, int uMsg, void *vParm1, void *vParm2)
{
	void **args;

	if(uMsg==TK_UMSG_INITMODULE)
	{
		args=vParm1;
		kernelproc=args[0];
		return(1);
	}

	return(0);
}
