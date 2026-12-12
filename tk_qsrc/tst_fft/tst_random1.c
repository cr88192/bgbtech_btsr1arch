int d[16];
int SATD (void) {
	int satd = 0, dd, k;
	for (dd=d[k=0]; k<16; dd=d[++k]) {
		satd += (dd < 0 ? -dd : dd);
	}
	return satd;
} 

int main()
{
	SATD();
}
