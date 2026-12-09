extern int lvnumplayers;

void ilinkMake(void)
{
}

void ilinkConnect(void)
{
}

/* joyTick(); in the program is a plain j, which the compiler of this toolchain does not make. */
__asm__(".set push\n.set noreorder\n.globl ilinkTick\nilinkTick:\nj joyTick\nnop\n.set pop");

int ilinkOKToTick(void)
{
	return 1;
}

int ilinkGetNumLocalPlayers(void)
{
	return lvnumplayers;
}

void ilinkSetNumLocalPlayers(int n)
{
}

int ilinkGetStartLocalPlayerNum(void)
{
	return 0;
}

int ilinkIsILinkGame(void)
{
	return 0;
}

void ilinkSetFramesi(int n)
{
}
