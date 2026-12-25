/*
Encode XG3 Ops.
XG3 will be considered a sub-mode of RISC-V Mode, and so will primarily be intended for cases where XG3 can express something more efficiently than a corresponding RISC-V op.
 */

#define BGBCC_USE_RELW23_XG3

int BGBCC_JX2X3_CheckRemapReg6Reg3(int reg)
{
	if((reg>=8) && (reg<=15))
		return(0+(reg&7));

//	if((reg>=8) && (reg<=11))
//		return(0+(reg&3));
//	if((reg>=24) && (reg<=27))
//		return(4+(reg&3));
	return(-1);
}

int BGBCC_JX2X3_CheckRemapReg6Reg3b(int reg)
{
	if((reg>=8) && (reg<=11))
		return(0+(reg&3));
	if((reg>=20) && (reg<=23))
		return(4+(reg&3));

#if 0
	if((reg>=18) && (reg<=19))
		return(0+(reg&1));
	if((reg>=26) && (reg<=27))
		return(2+(reg&1));

//	if((reg>=24) && (reg<=27))
//		return(0+(reg&3));
	if((reg>=20) && (reg<=21))
		return(4+(reg&1));
	if((reg>=10) && (reg<=11))
		return(6+(reg&1));
#endif

	return(-1);
}

int BGBCC_JX2X3_CheckRemapReg6Reg4(int reg)
{
	if((reg>=8) && (reg<=15))
		return(0+(reg&7));

	if((reg>=20) && (reg<=27))
		return(8+(reg&7));

//	if((reg>=8) && (reg<=11))
//		return(0+(reg&3));
//	if((reg>=24) && (reg<=27))
//		return(4+(reg&3));
	return(-1);
}

u16 BGBCC_JX2X3_CheckRepackOpwC0B(u32 opw)
{
	int rn, rm, ro;
	int rn5a, rm5a, rn3a, rm3a;
	int rn5m, rm5m, rn3m, rm3m;
	int rm3ba, rn3ba, rm3bm, rn3bm;
	int rn5z, i10u, i10n, i8s, i16u, i16n, i16s;
	
	rn=(opw>> 6)&63;
	rm=(opw>>16)&63;
	ro=(opw>>22)&63;
	
	i10u=(opw>>22)&1023;
	i10n=i10u|(~1023);
	i8s=(sbyte)i10u;

	i16u=(opw>>16)&65535;
	i16n=i16u|(~65535);
	i16s=(s16)i16u;

	rn5a=-1; rm5a=-1;	rn5z=-1;
	rn5m=-1;	rm5m=-1;
	if((rn==rm) && (rn>0) && (rn<32))
		{ rn5a=rn; }
	if(ro<32)
		{ rm5a=ro; }

	if((rn>0) && (rn<32) && (rm==0))
		{ rn5z=rn; }

	if((rn>1) && (rn<32))
		{ rn5m=rn; }
	if((rm>1) && (rm<32))
		{ rm5m=rm; }

	rn3a=BGBCC_JX2X3_CheckRemapReg6Reg3(rn5a);
	rm3a=BGBCC_JX2X3_CheckRemapReg6Reg3(rm5a);
	rn3m=BGBCC_JX2X3_CheckRemapReg6Reg3(rn5m);
	rm3m=BGBCC_JX2X3_CheckRemapReg6Reg3(rm5m);

//	rn4a=BGBCC_JX2X3_CheckRemapReg6Reg4(rn5a);
//	rm4a=BGBCC_JX2X3_CheckRemapReg6Reg4(rm5a);
//	rn4m=BGBCC_JX2X3_CheckRemapReg6Reg4(rn5m);
//	rm4m=BGBCC_JX2X3_CheckRemapReg6Reg4(rm5m);

	rn3ba=BGBCC_JX2X3_CheckRemapReg6Reg3b(rn5a);
	rm3ba=BGBCC_JX2X3_CheckRemapReg6Reg3b(rm5a);
	rn3bm=BGBCC_JX2X3_CheckRemapReg6Reg3b(rn5m);
	rm3bm=BGBCC_JX2X3_CheckRemapReg6Reg3b(rm5m);

	if((opw&0xF03F)==0x0012)		//LDIZ 2RI
	{
		if((rn5m>0) && (i16u<16))
			return(0x002|(rn5m<<3)|((i16u&31)<<8));
	}

	if((opw&0xF03F)==0x1012)		//LDIN 2RI
	{
		if((rn5m>0) && (i16n>=-16))
			return(0x002|(rn5m<<3)|((i16n&31)<<8));
	}

	if((opw&0xF03F)==0x2012)		//ADD 2RI
	{
		if((rn5m>0) && (i16s>=-16) && (i16s<16))
			return(0x003|(rn5m<<3)|((i16s&31)<<8));
	}

	if((opw&0xF03F)==0x000A)		//ADD 3RI
	{
		if((rn5z>0) && (i10u<16))
			return(0x002|(rn5z<<3)|((i10u&31)<<8));
		if((rn5a>0) && (i10u<16))
			return(0x003|(rn5a<<3)|((i10u&31)<<8));
		
		if((rn>0) && (rn<32) && (rm<32) && (i10u==0))
			return(0x000|(rn<<3)|(rm<<8));
	}

#if 1
	if((opw&0xF03F)==0x100A)		//ADD 3RIN
	{
		if((rn5z>0) && (i10n>=-16))
			return(0x002|(rn5z<<3)|((i10n&31)<<8));
		if((rn5a>0) && (i10n>=-16))
			return(0x003|(rn5a<<3)|((i10n&31)<<8));
	}
#endif

#if 1
	if((opw&0xF03F)==0x300A)		//ADDS.L 3RI
	{
		if((rn5z>0) && (i10u<16))
			return(0x002|(rn5z<<3)|((i10u&31)<<8));

		if((rn5a>0) && (i10u<16))
			return(0x004|(rn5a<<3)|((i10u&31)<<8));

		if((rn3a>=0) && (i10u<8))
			return(0x0006|(rn3m<<3)|((i10u&7)<<8));

		if((rn5m>0) && (rm5m>0) && (i10u==0))
			return(0x001|(rn5m<<3)|(rm5m<<8));

		if((rn3m>=0) && (rm3m>=0) && (i10u==0))
			return(0x0086|(rn3m<<3)|(rm3m<<8));

//		if((rn5m>=0) && (rm5m>=0) && (i10u==0))
//			return(0x0087|((rn3m&7)<<3)|((rm3m&7)<<8));
	}

	if((opw&0xF03F)==0x400A)		//ADDS.L 3RIN
	{
		if((rn5z>0) && (i10n>=-16))
			return(0x002|(rn5z<<3)|((i10u&31)<<8));

		if((rn5a>0) && (i10n>=-16))
			return(0x004|(rn5a<<3)|((i10n&31)<<8));

		if((rn3a>=0) && (i10n>=-8))
			return(0x0806|(rn3m<<3)|((i10u&7)<<8));
	}
#endif

#if 0
	if((opw&0xF03F)==0x302A)		//ADDU.L 3RI
	{
		if((rn5z>0) && (i10u<16))
			return(0x002|(rn5z<<3)|((i10u&31)<<8));

		if((rn3a>=0) && (i10u<8))
			return(0x0046|(rn3m<<3)|((i10u&7)<<8));
		
		if((rn3m>=0) && (rm3m>=0) && (i10u==0))
			return(0x00C6|(rn3m<<3)|(rm3m<<8));
		if((rn3bm>=0) && (rm3bm>=0) && (i10u==0))
			return(0x08C6|(rn3bm<<3)|(rm3bm<<8));

//		if((rn4m>=0) && (rm4m>=0) && (i10u==0))
//			return(0x5086|(rn4m<<3)|(rm4m<<8));

		if((rn5m>=0) && (rm5m>=0) && (i10u==0))
			return(0x28C6);
	}
	if((opw&0xF03F)==0x402A)		//ADDU.L 3RIN
	{
		if((rn5z>0) && (i10n>=-16))
			return(0x002|(rn5z<<3)|((i10u&31)<<8));

		if((rn3a>=0) && (i10n>=-8))
			return(0x0846|(rn3m<<3)|((i10u&7)<<8));
	}
#endif

#if 1
	if((opw&0xF03F)==0x800A)		//SHAD.L 3RI
	{
		if((rn3a>=0) && (i8s>=-8) && (i8s<8))
			return(0x10C6|(rn3a<<3)|((i8s&15)<<8));
	}
	if((opw&0xF03F)==0x802A)		//SHAD.Q 3RI
	{
		if((rn3a>=0) && (i8s>=-8) && (i8s<8))
			return(0x1046|(rn3a<<3)|((i8s&15)<<8));
	}

	if((opw&0xF03F)==0x900A)		//SHLD.L 3RI
	{
		if((rn3a>=0) && (i8s>=-8) && (i8s<8))
			return(0x1086|(rn3a<<3)|((i8s&15)<<8));
	}
	if((opw&0xF03F)==0x902A)		//SHLD.Q 3RI
	{
		if((rn3a>=0) && (i8s>=-8) && (i8s<8))
			return(0x1006|(rn3a<<3)|((i8s&15)<<8));
	}
#endif

#if 1
	if((opw&0xF03F)==0x2006)		//SW
	{
		if((rn5m>0) && (rm==2) && (i10u<32))
			return(0x4002|(rn<<3)|(i10u<<8));
		if((rn3m>=0) && (rm3m>=0) && (i10u<4))
			return(0x4084|(rn3m<<3)|(rm3m<<8)|(i10u<<11));
		if((rn3bm>=0) && (rm3bm>=0) && (i10u<4))
			return(0x4087|(rn3bm<<3)|(rm3bm<<8)|(i10u<<11));

		if((rn5m>=0) && (rm5m>=0) && (i10u<4))
			return(0x6084);
	}

	if((opw&0xF03F)==0x3006)		//SD
	{
		if((rn5m>0) && (rm==2) && (i10u<32))
			return(0x4003|(rn<<3)|(i10u<<8));
		if((rn3m>=0) && (rm3m>=0) && (i10u<4))
			return(0x40C4|(rn3m<<3)|(rm3m<<8)|(i10u<<11));
		if((rn3bm>=0) && (rm3bm>=0) && (i10u<4))
			return(0x40C7|(rn3bm<<3)|(rm3bm<<8)|(i10u<<11));

		if((rn5m>=0) && (rm5m>=0) && (i10u<4))
			return(0x60C4);
	}

	if((opw&0xF03F)==0xA006)		//LW
	{
		if((rn5m>0) && (rm==2) && (i10u<32))
			return(0x4000|(rn<<3)|(i10u<<8));
		if((rn3m>=0) && (rm3m>=0) && (i10u<4))
			return(0x4004|(rn3m<<3)|(rm3m<<8)|(i10u<<11));
		if((rn3bm>=0) && (rm3bm>=0) && (i10u<4))
			return(0x4007|(rn3bm<<3)|(rm3bm<<8)|(i10u<<11));

		if((rn5m>=0) && (rm5m>=0) && (i10u<4))
			return(0x6004);
	}

	if((opw&0xF03F)==0xB006)		//LD
	{
		if((rn5m>0) && (rm==2) && (i10u<32))
			return(0x4001|(rn<<3)|(i10u<<8));
		if((rn3m>=0) && (rm3m>=0) && (i10u<4))
			return(0x4044|(rn3m<<3)|(rm3m<<8)|(i10u<<11));
		if((rn3bm>=0) && (rm3bm>=0) && (i10u<4))
			return(0x4047|(rn3bm<<3)|(rm3bm<<8)|(i10u<<11));

		if((rn5m>=0) && (rm5m>=0) && (i10u<4))
			return(0x6044);
	}

	if((opw&0xF03F)==0x0006)		//SB
	{
		if((rn3m>=0) && (rm3m>=0) && !i10u)
			return(0x4085|(rn3m<<3)|(rm3m<<8));

		if((rn5m>=0) && (rm5m>=0) && !i10u)
			return(0x6085);
	}

	if((opw&0xF03F)==0x1006)		//SH
	{
		if((rn3m>=0) && (rm3m>=0) && !i10u)
			return(0x40C5|(rn3m<<3)|(rm3m<<8));

		if((rn5m>=0) && (rm5m>=0) && !i10u)
			return(0x60C5);
	}

	if((opw&0xF03F)==0x8006)		//LB
	{
		if((rn3m>=0) && (rm3m>=0) && !i10u)
			return(0x4005|(rn3m<<3)|(rm3m<<8));

		if((rn5m>=0) && (rm5m>=0) && !i10u)
			return(0x6005);
	}

	if((opw&0xF03F)==0x9006)		//LH
	{
		if((rn3m>=0) && (rm3m>=0) && !i10u)
			return(0x4045|(rn3m<<3)|(rm3m<<8));

		if((rn5m>=0) && (rm5m>=0) && !i10u)
			return(0x6045);
	}

#if 0
	if((opw&0xF03F)==0xA026)		//LWU
	{
		if((rn3m>=0) && (rm3m>=0) && (i10u<4))
			return(0x4005|(rn3m<<3)|(i10u<<11));

		if((rn5m>=0) && (rm5m>=0) && (i10u<4))
			return(0x6005);
	}
#endif

#endif

#if 1
	if((opw&0xF000F03FU)==0x00001002)	//ADD 3R
	{
		if((rn>0) && (rn<32) && (rm<32) && (ro==0))
			return(0x000|(rn<<3)|(rm<<8));

//		if((rn5a>0) && (rm5a>0))
//			return(0x001|(rn5a<<3)|(rm5a<<8));

		if((rn3a>=0) && (rm3a>=0))
			return(0x086|(rn3a<<3)|(rm3a<<8));
		if((rn3ba>=0) && (rm3ba>=0))
			return(0x0886|(rn3ba<<3)|(rm3ba<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x2086);
	}

	if((opw&0xF000F03FU)==0x10001002)	//SUB 3R
	{
		if((rn3a>=0) && (rm3a>=0))
			return(0x005|(rn3a<<3)|(rm3a<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x2005);
	}

	if((opw&0xF000F03FU)==0x50001002)	//AND 3R
	{
		if((rn3a>=0) && (rm3a>=0))
			return(0x0085|(rn3a<<3)|(rm3a<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x2085);
	}
	
	if((opw&0xF000F03FU)==0x60001002)	//OR 3R
	{
		if((rn3a>=0) && (rm3a>=0))
			return(0x00C5|(rn3a<<3)|(rm3a<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x20C5);
	}

	if((opw&0xF000F03FU)==0x70001002)	//XOR 3R
	{
		if((rn3a>=0) && (rm3a>=0))
			return(0x0045|(rn3a<<3)|(rm3a<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x2045);
	}
#endif

#if 1
	if((opw&0xF000F03FU)==0xC0005002)	//ADDS.L 3R
	{
		if((rn5m>0) && (rm5m>=0) && (ro==0))
			return(0x001|(rn5m<<3)|(rm5m<<8));

		if((rn3a>=0) && (rm3a>=0))
			return(0x0845|(rn3a<<3)|(rm3a<<8));
		if((rn3ba>=0) && (rm3ba>=0))
			return(0x0847|(rn3ba<<3)|(rm3ba<<8));

//		return(0x0847|(rn3a<<3)|(rm3a<<8));
		if((rn5a>=0) && (rm5a>=0))
			return(0x2845);
	}

	if((opw&0xF000F03FU)==0xC0005022)	//ADDU.L 3R
	{
		if((rn>0) && (rn<32) && (rm==0) && (ro==0))
			return(0x000|(rn<<3)|(rm<<8));

		if((rn3a>=0) && (rm3a>=0))
			return(0x08C5|(rn3a<<3)|(rm3a<<8));
		if((rn3ba>=0) && (rm3ba>=0))
			return(0x08C7|(rn3ba<<3)|(rm3ba<<8));

		if((rn3m>=0) && (rm3m>=0) && (ro==0))
			return(0x00C6|(rn3m<<3)|(rm3m<<8));
		if((rn3bm>=0) && (rm3bm>=0) && (ro==0))
			return(0x08C6|(rn3bm<<3)|(rm3bm<<8));

//		if((rn5m>=0) && (rm5m>=0) && (ro==0))
//			return(0x08C7|((rn3m&7)<<3)|((rm3m&7)<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x28C6);
	}

	if((opw&0xF000F03FU)==0xD0005002)	//SUBS.L 3R
	{
		if((rn3a>=0) && (rm3a>=0))
			return(0x0805|(rn3a<<3)|(rm3a<<8));
		if((rn3ba>=0) && (rm3ba>=0))
			return(0x0807|(rn3ba<<3)|(rm3ba<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x2805);
	}

	if((opw&0xF000F03FU)==0xD0005022)	//SUBU.L 3R
	{
		if((rn3a>=0) && (rm3a>=0))
			return(0x0885|(rn3a<<3)|(rm3a<<8));
		if((rn3ba>=0) && (rm3ba>=0))
			return(0x0887|(rn3ba<<3)|(rm3ba<<8));

		if((rn5a>=0) && (rm5a>=0))
			return(0x2885);
	}

#endif

	return(0xFFFF);
}

int BGBCC_JX2X3_CheckOpPairAlias(u32 opw1, u32 opw2)
{
	int rn1, rm1, ro1;
	int rn2, rm2, ro2;
	
	rn1=(opw1>> 6)&63;
	rm1=(opw1>>16)&63;
	ro1=(opw1>>22)&63;
	
	rn2=(opw2>> 6)&63;
	rm2=(opw2>>16)&63;
	ro2=(opw2>>22)&63;

	if((rn1==rn2) || (rn1==rm2) || (rn1==ro2))
		return(1);
	if((rn2==rn1) || (rn2==rm1) || (rn2==ro1))
		return(1);
	return(0);
}


int BGBCC_JX2X3_CheckRepack1(
	BGBCC_JX2_Context *ctx, s64 *ropw1)
{
	s64 opw1;
	u16 opw1c;
	int ix;
	
	opw1=*ropw1;
	if(opw1<0)
		return(0);
	
	if((opw1&3)==3)
	{
		if(ctx->op_is_wex2&4)
		{
			*ropw1=-1;
			return(1);
		}
		return(0);
	}
	
	if((!ctx->is_simpass) && (((u32)opw1)==opw1) &&
		(ctx->is_fixed32&0x40))
	{
		opw1c=BGBCC_JX2X3_CheckRepackOpwC0B(opw1);
		if(!(opw1c&0x8000))
		{
			ix=(opw1c&7)|(((opw1c>>6)&3)<<3)|(((opw1c>>11)&3)<<5);
			if(opw1c&0x2000)
			{
				if(opw1c&0x4000)
				{
					ctx->stat_opc_xg3c_m1t++;
					ctx->stat_opc_xg3c_m1b[ix]++;
				}else
				{
					ctx->stat_opc_xg3c_m0t++;
					ctx->stat_opc_xg3c_m0b[ix]++;
				}
			}else
			{
				if(opw1c&0x4000)
				{
					ctx->stat_opc_xg3c_b1t++;
					ctx->stat_opc_xg3c_b1b[ix]++;
				}else
				{
					ctx->stat_opc_xg3c_b0t++;
					ctx->stat_opc_xg3c_b0b[ix]++;
				}
			}
		}
	}
	
//	if(ctx->op_is_wex2&4)
	if((ctx->op_is_wex2&4) &&
		((opw1&0x18)!=0x18) &&
		((opw1&0x03)!=0x03) )
	{
		if(ctx->op_is_wex2&1)
		{
			opw1=opw1&(~3);
			opw1=opw1|1;
		}else
		{
			opw1=opw1&(~3);
			opw1=opw1|0;
		}
	}
	
	*ropw1=opw1;
	return(0);
}

int BGBCC_JX2X3_CheckRepack3(
	BGBCC_JX2_Context *ctx, s64 *ropw1, s64 *ropw2, s64 *ropw3)
{
	BGBCC_JX2X3_CheckRepack1(ctx, ropw1);
	BGBCC_JX2X3_CheckRepack1(ctx, ropw2);
	BGBCC_JX2X3_CheckRepack1(ctx, ropw3);
	return(0);
}

int BGBCC_JX2X3_CheckRepack4(
	BGBCC_JX2_Context *ctx,
	s64 *ropw1, s64 *ropw2,
	s64 *ropw3, s64 *ropw4)
{
	BGBCC_JX2X3_CheckRepack1(ctx, ropw1);
	BGBCC_JX2X3_CheckRepack1(ctx, ropw2);
	BGBCC_JX2X3_CheckRepack1(ctx, ropw3);
	BGBCC_JX2X3_CheckRepack1(ctx, ropw4);
	return(0);
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2, s64 *ropw3)
{
	s64 opw1, opw2, opw3;
	
//	return(0);
		
//	if((((s32)imm)==imm) || (((u32)imm)==imm))
	if(((imm>>32)==0) || ((imm>>32)==-1))
	{
		*ropw1=0x0000001AU |
			(((imm>> 8)&0xFFFF)<<16) |
			(((imm>>24)&0x00FF)<< 8) ;
		*ropw2=opwb|
			((rm&63)<<16)|
			((rn&63)<<6)|
			((imm&255)<<22) |
			(((imm>>32)&1)<<30);
		return(1);
	}
	
	if(ropw3)
	{
		opw1=0x0000001AU|
			(((imm>>32)&0xFFFF)<<16)|
			(((imm>>48)&0x00FF)<< 8);
		opw2=0x0000001AU |
			(((imm>> 8)&0xFFFF)<<16) |
			(((imm>>24)&0x00FF)<< 8) ;
//		opw1|=((imm>>60)&7)<<5;
//		opw2|=((imm>>57)&7)<<5;
		opw1|=((imm>>59)&7)<<5;
		opw2|=((imm>>56)&7)<<5;

		opw3=opwb|
			((rm&63)<<16)|
			((rn&63)<<6)|
			((imm&255)<<22) |
			(((imm>>62)&3)<<30) ;
//			(((imm>>63)&1)<<30) |
//			(((imm>>56)&1)<<31);
		*ropw1=opw1;
		*ropw2=opw2;
		*ropw3=opw3;
		return(1);
	}
	
	return(0);
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm10sB(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2, s64 *ropw3)
{
	s64 opw1, opw2;
	
//	return(0);
	
	if((imm>=(-512)) && (imm<=( 511)))
	{
		*ropw1=opwb|((rm&63)<<16)|((rn&63)<<6)|((imm&1023)<<22);
		return(1);
	}
	
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
		opwb, rm, imm, rn, ropw1, ropw2, ropw3));
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10sB(ctx,
		opwb, rm, imm, rn, ropw1, ropw2, NULL));
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm10uB(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2, s64 *ropw3)
{
	s64 opw1, opw2;
	
//	return(0);
	
	if((imm>=0) && (imm<=1023))
	{
		*ropw1=opwb|((rm&63)<<16)|((rn&63)<<6)|((imm&1023)<<22);
		return(1);
	}
	
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
		opwb, rm, imm, rn, ropw1, ropw2, ropw3));
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm10u(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10uB(ctx,
		opwb, rm, imm, rn, ropw1, ropw2, NULL));
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	
//	return(0);
	
	if((imm>=0) && (imm<=511))
	{
		*ropw1=opwb|((rm&63)<<16)|((rn&63)<<6)|((imm&511)<<22);
		return(1);
	}
	
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
		opwb, rm, imm, rn, ropw1, ropw2, NULL));
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm9uB(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2, s64 *ropw3)
{
	s64 opw1, opw2;
	
//	return(0);
	
	if((imm>=0) && (imm<=511))
	{
		*ropw1=opwb|((rm&63)<<16)|((rn&63)<<6)|((imm&511)<<22);
		return(1);
	}
	
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
		opwb, rm, imm, rn, ropw1, ropw2, ropw3));
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int shr, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	s64 immsc;
	int immfr;
	
//	return(0);
	
	immsc=imm>>shr;
	immfr=imm&((1<<shr)-1);
	
	if((immsc>=(-512)) && (immsc<=( 511)) && !immfr)
	{
		*ropw1=opwb|((rm&63)<<16)|((rn&63)<<6)|((immsc&1023)<<22);
		return(1);
	}
	
	if(!immfr)
	{
		return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
			opwb, rm, immsc, rn, ropw1, ropw2, NULL));
	}
	
	return(0);
}


int BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int isimm29s, isimm33s;
	
//	return(0);
	
	isimm29s=0;
	isimm33s=0;
	if((((s32)(imm<<3))>>3)==imm)
		isimm29s=1;
//	if(((s32)(imm))==imm)
//	if((((s32)imm)==imm) || (((u32)imm)==imm))
	if(((imm|(~0xFFFFFFFFLL))==imm) || (((u32)imm)==imm))
		isimm33s=1;
	
//	if((((s32)imm)==imm) || (((u32)imm)==imm))
//	if(isimm29s)
	if(isimm33s)
	{
		*ropw1=0x0000001AU |
			(((imm>> 4)&0xFFFF)<<16) |
			(((imm>>20)&0x00FF)<< 8) |
			(((imm>>29)&0x0007)<< 5) ;
		*ropw2=opwb|
			((rm&63)<<16)|
			((rn&63)<<6)|
			((imm&15)<<22) |
			(((imm>>28)&1)<<26) |
			(((imm>>32)&1)<<27);
		return(1);
	}
	
	return(0);
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm6s(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	
//	return(0);
	
	if((imm>=(-32)) && (imm<=( 31)))
	{
		*ropw1=opwb|((rm&63)<<16)|((rn&63)<<6)|((imm&63)<<22);
		return(1);
	}
	
	return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
		opwb, rm, imm, rn, ropw1, ropw2));
}

int BGBCC_JX2X3_CheckEncodeRRIRJ_Imm24s(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, int ro, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int isimm24s;
	
//	return(0);
	
	isimm24s=0;
	if((((s32)(imm<<8))>>8)==imm)
		isimm24s=1;
	
//	if((((s32)imm)==imm) || (((u32)imm)==imm))
	if(isimm24s)
	{
		*ropw1=0x0000001AU |
			(((imm>> 0)&0xFFFF)<<16) |
			(((imm>>16)&0x00FF)<< 8) ;
		*ropw2=opwb|
			((rm&63)<<16) |
			((rn&63)<< 6) |
			((ro&63)<<22) ;
		return(1);
	}
	
	return(0);
}

int BGBCC_JX2X3_CheckEncodeRRRJ(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int sid, int rm, int ro, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int isimm24s;
	
//	return(0);
	
	*ropw1=0x0000001EU |
		(((sid>> 0)&0xFFFF)<<16) ;
	*ropw2=opwb|
		((rm&63)<<16) |
		((rn&63)<< 6) |
		((ro&63)<<22) ;
	return(1);
	
	return(0);
}


int BGBCC_JX2X3_CheckEncodeLd2RDRJ(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int sdu, int rm, int ro, int disp, int rn,
	int sc, int fixsc,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int disp1;
	int isimm24s;
	
	if(!(ctx->has_ldop&1))
		return(0);
	
	if((sc!=fixsc) && (ro&63))
	{
		if((disp&511)!=disp)
			return(0);

		*ropw1=0x0000001EU |
			((sdu&   15)<<28) |
			(1U<<27) | ((sc&3)<<9) |
			((disp&2047)<<16) ;
		*ropw2=opwb|
			((rm&63)<<16) |
			((rn&63)<< 6) |
			((ro&63)<<22) ;
		return(1);
	}else if(ro&63)
	{
		if((disp&2047)!=disp)
			return(0);
		*ropw1=0x0000001EU |
			((sdu&   15)<<28) |
			((disp&2047)<<16) ;
		*ropw2=opwb|
			((rm&63)<<16) |
			((rn&63)<< 6) |
			((ro&63)<<22) ;
		return(1);
	}else
	{
		disp1=disp>>fixsc;
		if((disp1<<fixsc)!=disp)
			return(0);
		if((disp1&65535)!=disp1)
			return(0);

		*ropw1=0x0000001EU |
			((sdu&   15)<<28) |
			(((disp1>>4)&2047)<<16) |
			(1U<<15);
		*ropw2=opwb|
			((rm&63)<<16) |
			((rn&63)<< 6) |
			((disp1&15)<<22)|
			(((disp1>>15)&3)<<26) ;
		return(1);
	}
	return(0);
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm17sI(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int isimm17s;
	
//	return(0);
	
	isimm17s=0;
	if((((s32)(imm<<15))>>15)==imm)
		isimm17s=1;
	
//	if((((s32)imm)==imm) || (((u32)imm)==imm))
	if(isimm17s)
	{
//		*ropw1=0x0800001EU |
		*ropw1=0x0000801EU |
			(((imm>> 4)&0x07FF)<<16) ;
		*ropw2=opwb|
			((rm&63)<<16)|
			((rn&63)<<6)|
			((imm&15)<<22) |
			(((imm>>15)&3)<<26);
		return(1);
	}
	
	return(0);
}

int BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2)
{
	u16 imm_f16;
	u32 imm_dp32;
	int rt;

	if(!(ctx->has_fpim&1))
		return(0);
		
//	if(imm<0)
//		return(0);

#if 0
	if(((u16)imm)==imm)
	{
		if(imm && (imm<64))
			return(0);
			
		return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm17sI(
			ctx, opwb, rm, imm, rn, ropw1, ropw2));
	}
#endif

	if((imm>>32)==0)
		return(0);
	if((imm>>32)==-1)
		return(0);

#if 1
	if(((imm>>32)<<32)==imm)
	{
		return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(
			ctx, opwb, rm, (u32)(imm>>32), rn, ropw1, ropw2));
	}
#endif

#if 1
	rt=BGBCC_JX2_ConstConvDoublePack32(imm, &imm_dp32);
	if(rt>0)
	{
		return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(
			ctx, opwb, rm, 0xFFFFFFFF00000000LL|imm_dp32, rn, ropw1, ropw2));
	}
#endif

#if 0
	rt=BGBCC_JX2_ConstConvDoubleToHalf(imm, &imm_f16);
	if(rt>0)
	{
		return(BGBCC_JX2X3_CheckEncodeRIRJ_Imm17sI(
			ctx, opwb, rm, imm_f16, rn, ropw1, ropw2));
	}
#endif

	return(0);
}


int BGBCC_JX2X3_CheckEncodeIRJ_Imm6I(
	BGBCC_JX2_Context *ctx,
	s64 opwb, s64 imm, int reg,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int isimm29s, isimm33s;
	
	isimm29s=0;
	isimm33s=0;
	if((((s32)(imm<<3))>>3)==imm)
		isimm29s=1;
	if((((s32)imm)==imm) || (((u32)imm)==imm))
		isimm33s=1;
	
	if(isimm33s)
	{
		*ropw1=0x0000001AU |
			(((imm>> 4)&0xFFFF)<<16) |
			(((imm>>20)&0x00FF)<< 8) |
			(((imm>>29)&0x0007)<< 5) ;
		*ropw2=opwb|
			((reg&63)<<6)|
			((imm&15)<<16) |
			(((imm>>28)&1)<<20) |
			(((imm>>32)&1)<<21);
		return(1);
	}
	
	return(0);
}


int BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int disp, int shr,
	s64 *ropw1, s64 *ropw2)
{
	s64 opw1, opw2;
	int disp10;
	int isimm17s, isdisp10s;
	
//	return(0);
	
	if(disp&((1<<shr)-1))
		return(0);
	
	disp10=disp>>shr;
	
	isimm17s=0;
	isdisp10s=0;
	if((((s32)(imm<<15))>>15)==imm)
		isimm17s=1;
	if((((s32)(disp10<<22))>>22)==disp10)
		isdisp10s=1;
	
	if(isimm17s && isdisp10s)
	{
		*ropw1=0x0800801EU |
			(((imm>> 4)&0x07FF)<<16) ;
		*ropw2=opwb|
			(disp10<<22)|
			((rm&63)<<16)|
			((imm&15)<<6) |
			(((imm>>15)&3)<<10);
		return(1);
	}
	
	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegRegReg(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int ro, int rn)
{
	s64 opw1, opw2, opw3;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

//	return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	ro=BGBCC_JX2RV_NormalizeReg(ctx, ro);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, ro) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);

#if 0
	if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
		BGBCC_JX2RV_CheckRegIsGPR(ctx, ro) &&
		BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
		!(ctx->op_is_wex2&4))
	{
		/* Check if we should reject and fall back to RV op */
		if(	(nmid==BGBCC_SH_NMID_ADD) ||
			(nmid==BGBCC_SH_NMID_SUB) ||
			(nmid==BGBCC_SH_NMID_AND) ||
			(nmid==BGBCC_SH_NMID_OR) ||
			(nmid==BGBCC_SH_NMID_XOR) ||
			(nmid==BGBCC_SH_NMID_ADDSL) ||
			(nmid==BGBCC_SH_NMID_SUBSL) ||

			(nmid==BGBCC_SH_NMID_SHAD) ||
			(nmid==BGBCC_SH_NMID_SHLD) ||
			(nmid==BGBCC_SH_NMID_SHADQ) ||
			(nmid==BGBCC_SH_NMID_SHLDQ) ||
			(nmid==BGBCC_SH_NMID_SHAR) ||
			(nmid==BGBCC_SH_NMID_SHLR) ||
			(nmid==BGBCC_SH_NMID_SHARQ) ||
			(nmid==BGBCC_SH_NMID_SHLRQ) ||

			0)
		{
			return(0);
		}
	}
#endif

	opw1=-1;
	opw2=-1;
	opw3=-1;

	switch(nmid)
	{
	case BGBCC_SH_NMID_ADD:
		opw1=0x00001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_ADDX:
		if(!(ctx->has_alux&1))
			break;
		opw1=0x00001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SUB:
		opw1=0x10001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SUBX:
		if(!(ctx->has_alux&1))
			break;
		opw1=0x10001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DMULS:
	case BGBCC_SH_NMID_MULL:
		opw1=0x20001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MULSQ:
		opw1=0x20001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DMULU:
		opw1=0x30001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MULUQ:
		opw1=0x30001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_LEAB:
		opw1=0x40000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_LEAW:
		opw1=0x50000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_LEAL:
		opw1=0x60000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_LEAQ:
		opw1=0x70000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

#if 1
	case BGBCC_SH_NMID_MIN:
		opw1=0x40001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MAX:
		opw1=0x40001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_AND:
		opw1=0x50001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_ANDX:
		if(!(ctx->has_alux&1))
			break;
		opw1=0x50001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_OR:
		opw1=0x60001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_ORX:
		if(!(ctx->has_alux&1) && !(ctx->has_pushx2&1))
			break;
		opw1=0x60001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_XOR:
		opw1=0x70001002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_XORX:
		if(!(ctx->has_alux&1))
			break;
		opw1=0x70001022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
#endif

#if 1
	case BGBCC_SH_NMID_PADDW:
		opw1=0x00002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PADDL:
		opw1=0x00002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSUBW:
		opw1=0x10002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSUBL:
		opw1=0x10002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_SHAR:
		opw1=0x20002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHARQ:
		opw1=0x20002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHLR:
		opw1=0x30002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHLRQ:
		opw1=0x30002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PCSELTW:
		opw1=0x40002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PCSELTL:
		opw1=0x40002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PADDF:
	case BGBCC_SH_NMID_PADDFA:
		opw1=0x50002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PADDFX:
	case BGBCC_SH_NMID_PADDFAX:
		opw1=0x50002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSUBF:
	case BGBCC_SH_NMID_PSUBFA:
		opw1=0x60002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSUBFX:
	case BGBCC_SH_NMID_PSUBFAX:
		opw1=0x60002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULF:
	case BGBCC_SH_NMID_PMULFA:
		opw1=0x70002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULFX:
	case BGBCC_SH_NMID_PMULFAX:
		opw1=0x70002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
#endif

#if 1
	case BGBCC_SH_NMID_MOVHD:
		opw1=0x80002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVLD:
		opw1=0x80002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVHLD:
		opw1=0x90002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVLHD:
		opw1=0x90002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PSCHEQW:
		opw1=0xA0002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSCHEQB:
		opw1=0xA0002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSCHNEW:
		opw1=0xB0002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSCHNEB:
		opw1=0xB0002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_BLKUTX1:
		opw1=0xC0002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BLKUTX2:
		opw1=0xC0002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PADDH:
		opw1=0xD0002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PADDXD:
		opw1=0xD0002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSUBH:
		opw1=0xE0002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSUBXD:
		opw1=0xE0002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULH:
		opw1=0xF0002002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULXD:
		opw1=0xF0002022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVTT:
		opw1=0x10003002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_PADDXD:
//		opw1=0x10003022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;

	case BGBCC_SH_NMID_ROTL:
		opw1=0x20003002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHARX:
		opw1=0x20003022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_ROTR:
		opw1=0x30003002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHLRX:
		opw1=0x30003022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MULHSQ:
		opw1=0x40003002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHADX:
		opw1=0x40003022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MULHUQ:
		opw1=0x50003002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHLDX:
		opw1=0x50003022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

//	case BGBCC_SH_NMID_ROTLL:
//		opw1=0x60003002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_ROTLX:
		opw1=0x60003022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_CSELT:
		opw1=0x00005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_PADDXD:
//		opw1=0x00005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_PMULSW:
		opw1=0x10005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULUW:
		opw1=0x10005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MULSL:
		opw1=0x20005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_DMULSQ:
//		opw1=0x20005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_MULUL:
		opw1=0x30005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_DMULUQ:
//		opw1=0x30005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;

	case BGBCC_SH_NMID_SHAD:
		opw1=0x40005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHADQ:
		opw1=0x40005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_SHLD:
		opw1=0x50005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SHLDQ:
		opw1=0x50005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PMULSLW:
		opw1=0x60005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULULW:
		opw1=0x60005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULSHW:
		opw1=0x70005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULUHW:
		opw1=0x70005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FADD:
		opw1=0x80005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FADDX:
		opw1=0x80005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FSUB:
		opw1=0x90005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FSUBX:
		opw1=0x90005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMUL:
		opw1=0xA0005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMULX:
		opw1=0xA0005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMAC:
		opw1=0xB0005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMACX:
		opw1=0xB0005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
#endif

#if 1
	case BGBCC_SH_NMID_ADDSL:
		opw1=0xC0005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_ADDUL:
		opw1=0xC0005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SUBSL:
		opw1=0xD0005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_SUBUL:
		opw1=0xD0005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MULSW:
		opw1=0xE0005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_MULSW:
//		opw1=0xE0005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_MULUW:
		opw1=0xF0005002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_MULUW:
//		opw1=0xF0005022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;


	case BGBCC_SH_NMID_MACSL:
		opw1=0x00006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MACUL:
		opw1=0x10006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DMACSL:
		opw1=0x20006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DMACUL:
		opw1=0x30006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_DIVSQ:
		opw1=0x40006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DIVUQ:
		opw1=0x40006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MODSQ:
		opw1=0x50006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MODUQ:
		opw1=0x50006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FDIV:
		ctx->nsz_patchzone++;
		opw1=0x60006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FDIVX:
		ctx->nsz_patchzone++;
		opw1=0x60006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_FDIVA:
//		opw1=0x70006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
//	case BGBCC_SH_NMID_FDIVXA:
//		opw1=0x70006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;

//	case BGBCC_SH_NMID_BLKUTX3H:
//		opw1=0x80006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_BLKUTX3H:
		opw1=0x80006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_BLERP:
//		opw1=0x90006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_BLKUTX3L:
		opw1=0x90006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_BLINTA:
//		opw1=0xA0006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
//	case BGBCC_SH_NMID_BLINT:
//		opw1=0xA0006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_BITSEL:
		opw1=0xB0006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BITSELX:
		opw1=0xB0006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BLKUAB1:
		opw1=0xC0006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BLKUAB2:
		opw1=0xC0006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FADDG:
		opw1=0xD0006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_FADDI:
//		opw1=0xD0006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_FSUBG:
		opw1=0xE0006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_FSUBI:
//		opw1=0xE0006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_FMULG:
		opw1=0xF0006002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_FMULI:
//		opw1=0xD0006022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		break;
#endif

#if 1
	case BGBCC_SH_NMID_FADDA:
		opw1=0x00007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMIN:
		opw1=0x00007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FSUBA:
		opw1=0x10007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMAX:
		opw1=0x10007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMULA:
		opw1=0x20007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BITNN:
		opw1=0x20007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVHW:
		opw1=0x30007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVLW:
		opw1=0x30007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DIVSL:
		opw1=0x40007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_DIVUL:
		opw1=0x40007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MODSL:
		opw1=0x50007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MODUL:
		opw1=0x50007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_RGB5CCENC1:
		opw1=0x60007002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMULF8H:
		opw1=0x60007022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_TST:
	case BGBCC_SH_NMID_TSTQ:
//		opw1=0x10008022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		opw1=0x20008022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		opw1=0x90009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_NTST:
//		opw1=0x20008022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		opw1=0x10008022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		opw1=0x80009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;


	case BGBCC_SH_NMID_CMPQEQ:
	case BGBCC_SH_NMID_CMPEQ:
		opw1=0x40009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CMPQGT:
	case BGBCC_SH_NMID_CMPGT:
		opw1=0x50009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CMPQNE:
//	case BGBCC_SH_NMID_CMPNE:
		opw1=0x60009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CMPQGE:
	case BGBCC_SH_NMID_CMPGE:
		opw1=0x70009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_CMPQLT:
//	case BGBCC_SH_NMID_CMPLT:
		opw1=0x50009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CMPQLE:
//	case BGBCC_SH_NMID_CMPLE:
		opw1=0x70009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		break;

#if 1
	case BGBCC_SH_NMID_CMPQLTU:
//	case BGBCC_SH_NMID_CMPLT:
		opw1=0xA0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CMPQLEU:
//	case BGBCC_SH_NMID_CMPLT:
//		opw1=0xB0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		opw1=0xB0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
#endif

	case BGBCC_SH_NMID_CMPQHI:
	case BGBCC_SH_NMID_CMPHI:
		opw1=0xA0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CMPQHS:
	case BGBCC_SH_NMID_CMPHS:
//		opw1=0xB0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		opw1=0xB0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		break;

#if 1
	case BGBCC_SH_NMID_FCMPEQ:
		opw1=0xD0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FCMPGT:
//		opw1=0xE0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		opw1=0xE0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FCMPGE:
//		opw1=0xF0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		opw1=0xF0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FCMPLT:
//		opw1=0xE0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		opw1=0xE0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FCMPLE:
//		opw1=0xF0009022U|((rm&63)<<22)|((ro&63)<<16)|((rn&63)<<6);
		opw1=0xF0009022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
#endif

#endif

	case BGBCC_SH_NMID_CMPXEQ:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x4000,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXNE:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x5000,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXGT:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x6000,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXGE:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x7000,
			ro, rm, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXLT:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x6000,
			ro, rm, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXLE:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x7000,
			rm, ro, rn, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_TSTX:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x8000,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_NTSTX:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0x9000,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXGTU:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0xA000,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXGEU:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0xB000,
			ro, rm, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXLTU:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0xA000,
			ro, rm, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_CMPXLEU:
		if(!(ctx->has_alux&1))
			break;
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x60003022U, 0xB000,
			rm, ro, rn, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_RGB5CCENC2:
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0x80006022U, 0xA000,
			rm, ro, rn, &opw1, &opw2);
		break;


	case BGBCC_SH_NMID_BLKUVF1VL:
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0xC0007002U, 0x0040,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_BLKUVF1VH:
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0xC0007002U, 0x0041,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_BLKUVF1SL:
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0xC0007002U, 0x0042,
			rm, ro, rn, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_BLKUVF1SH:
		BGBCC_JX2X3_CheckEncodeRRRJ(ctx, 0xC0007002U, 0x0043,
			rm, ro, rn, &opw1, &opw2);
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegRegReg(ctx, nmid, rm, ro, rn);
		
		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegReg(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int rn)
{
	s64 opw1, opw2, opw3;
	int crm, crn, rm1, rn1;
	int nm1;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	if(	(nmid==BGBCC_SH_NMID_CMPQEQ) ||
		(nmid==BGBCC_SH_NMID_CMPQGT) ||
		(nmid==BGBCC_SH_NMID_CMPQNE) ||
		(nmid==BGBCC_SH_NMID_CMPQGE))
	{
		if(!(ctx->has_jcmp&16))
			return(0);
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(
			ctx, nmid, rn, rm, BGBCC_SH_REG_RQ0));
	}

	if(	(nmid==BGBCC_SH_NMID_CMPEQ) ||
		(nmid==BGBCC_SH_NMID_CMPGT) ||
		(nmid==BGBCC_SH_NMID_CMPGE) )
	{
		if(!(ctx->has_jcmp&16))
			return(0);
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(
			ctx, nmid, rn, rm, BGBCC_SH_REG_RQ0));
	}
	
	if(nmid==BGBCC_SH_NMID_SWAPB)
	{
		return(BGBCC_JX2X3_TryEmitOpRegImmReg(
			ctx, BGBCC_SH_NMID_PSHUFB, rm, 0xB1, rn));
	}
	
	if(nmid==BGBCC_SH_NMID_SWAPW)
	{
		return(BGBCC_JX2X3_TryEmitOpRegImmReg(
			ctx, BGBCC_SH_NMID_PSHUFW, rm, 0xB1, rn));
	}
	
	nm1=-1;
	if(nmid==BGBCC_SH_NMID_MOV)
	{
		if(	BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) &&
			BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn) )
				nm1=BGBCC_SH_NMID_ADD;
	}
	if(nmid==BGBCC_SH_NMID_EXTSL)
		nm1=BGBCC_SH_NMID_ADDSL;
	if(nmid==BGBCC_SH_NMID_EXTUL)
		nm1=BGBCC_SH_NMID_ADDUL;

	if(	(nmid==BGBCC_SH_NMID_XMOV) ||
		(nmid==BGBCC_SH_NMID_MOVX2))
	{
		if((nm1<0) && ((ctx->has_alux&1) || (ctx->has_pushx2&1)))
			nm1=BGBCC_SH_NMID_ORX;

//		if(ctx->has_alux&1)
//		if((nm1<0) && (ctx->has_alux&1))
//			nm1=BGBCC_SH_NMID_ADDX;
			
//		if(ctx->has_simdx2&1)
//		if((nm1<0) && (ctx->has_simdx2&1))
//		{
//			nm1=BGBCC_SH_NMID_PADDFX;
//		}
	}
	
	if(nm1>0)
	{
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(
			ctx, nm1, rm, BGBCC_SH_REG_RQ0, rn));
	}

	nm1=-1;
//	if(nmid==BGBCC_SH_NMID_FNEG)
//		nm1=BGBCC_SH_NMID_FSUB;
	if(nmid==BGBCC_SH_NMID_NEG)
		nm1=BGBCC_SH_NMID_SUB;

	if(nm1>0)
	{
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(
			ctx, nm1, BGBCC_SH_REG_RQ0, rm, rn));
	}

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
	{
		if(nmid!=BGBCC_SH_NMID_MOV)
			return(0);
	}

	opw1=-1;
	opw2=-1;
	opw3=-1;

	switch(nmid)
	{
#if 0
	case BGBCC_SH_NMID_NOT:
		opw1=0xC0001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_NOTX:
		opw1=0xC0001022U|((rm&63)<<16)|((rn&63)<<6);
		break;
#endif

	case BGBCC_SH_NMID_EXTSB:
		opw1=0xC2001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_EXTUB:
		opw1=0xC2001022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_EXTSW:
		opw1=0xC2401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_EXTUW:
		opw1=0xC2401022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_EXTSL:
		opw1=0xC1401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_EXTUL:
		opw1=0xC1401022U|((rm&63)<<16)|((rn&63)<<6);
		break;


	case BGBCC_SH_NMID_FLDCF:
		opw1=0xD0001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FLDCFH:
		opw1=0xD0401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FLDCI:
		opw1=0xD0801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FLDCH:
		opw1=0xD0C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FLDCIU:
		opw1=0xD3C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FSTCF:
		opw1=0xD1001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FSTCFH:
		opw1=0xD1401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FSTCI:
		opw1=0xD1801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FSTCH:
		opw1=0xD1C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FNEG:
		opw1=0xD2001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FABS:
		opw1=0xD2401002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FNEGX:
		rm1=rm+1;		rn1=rn+1;
		opw1=0xD2001002U|((rm1&63)<<16)|((rn1&63)<<6);
		break;
	case BGBCC_SH_NMID_FABSX:
		rm1=rm+1;		rn1=rn+1;
		opw1=0xD2401002U|((rm1&63)<<16)|((rn1&63)<<6);
		break;

//	case BGBCC_SH_NMID_FLDCIU:
//		opw1=0xD3C01002U|((rm&63)<<16)|((rn&63)<<6);
//		break;
//	case BGBCC_SH_NMID_FLDCXIU:
//		opw1=0xD3C01022U|((rm&63)<<16)|((rn&63)<<6);
//		break;

	case BGBCC_SH_NMID_RGB5SHR1:
		opw1=0xE0001002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PMORTL:
		opw1=0xE0401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PMORTQ:
		opw1=0xE0401022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_RGB5PCK32:
		opw1=0xE0801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_RGB5PCK64:
		opw1=0xE0801022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_RGB5UPCK32:
		opw1=0xE0C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_RGB5UPCK64:
		opw1=0xE0C01022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_RGB32PCK64:
		opw1=0xE1001022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_RGB32UPCK64:
		opw1=0xE1401022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PLDCM8SH:
		opw1=0xE2001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PLDCM8UH:
		opw1=0xE2001022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PSTCM8SH:
		opw1=0xE2801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PSTCM8UH:
		opw1=0xE2801022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PLDCH:
		opw1=0xE3001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PLDCHH:
		opw1=0xE3001022U|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_PLDCEH:
//		opw1=0xE3401002U|((rm&63)<<16)|((rn&63)<<6);
//		break;
	case BGBCC_SH_NMID_PLDCEHH:
		opw1=0xE3401022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PSTCH:
		opw1=0xE3801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
//	case BGBCC_SH_NMID_PSTCHH:
//		opw1=0xE3801022U|((rm&63)<<16)|((rn&63)<<6);
//		break;

	case BGBCC_SH_NMID_BSWAPUL:
		opw1=0xA3C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BSWAPQ:
		opw1=0xA3C01022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BSWAPL:
		opw1=0xA3C01002U|((rm&63)<<16)|((rn&63)<<6);
//		opw2=0xC0005002U|(0<<22)|((rn&63)<<16)|((rn&63)<<6);
		opw2=0xC1401002U|((rn&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_BSWAPW:
		opw1=0xA3C01022U|((rm&63)<<16)|((rn&63)<<6);
		opw2=0x0000802AU|((-48)<<22)|((rn&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BSWAPUW:
		opw1=0xA3C01022U|((rm&63)<<16)|((rn&63)<<6);
		opw2=0x0000902AU|((-48)<<22)|((rn&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_BSWAPX:
		if((rm&0x3E)!=(rn&0x3E))
		{
			opw1=0xA3C01022U|(((rm&0x3E)+0)<<16)|(((rn&0x3E)+1)<<6);
			opw2=0xA3C01022U|(((rm&0x3E)+1)<<16)|(((rn&0x3E)+0)<<6);
			break;
		}else
		{
			opw1=0xA3C01022U|(((rm&0x3E)+0)<<16)|(5<<6);
			opw2=0xA3C01022U|(((rm&0x3E)+1)<<16)|(((rn&0x3E)+0)<<6);
			opw3=0x00001002U|(0<<22)|(5<<16)|(((rn&0x3E)+1)<<6);

//			opw1=0xA3C01022U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		
	case BGBCC_SH_NMID_CONVFXI:
		opw1=0x83C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CONVFLI:
		opw1=0x83C01022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	
	case BGBCC_SH_NMID_PCVTHTOF8:
		opw1=0xA0001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PCVTF8TOH:
		opw1=0xA0401002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PCVTH2AL:
		opw1=0xF3001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PCVTAL2H:
		opw1=0xF3401002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVZT:
		opw1=0x82801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_XMOVZT:
		opw1=0x82801022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_CLZ:
		opw1=0xC0801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_CLZQ:
		opw1=0xC0801022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PCVTSW2H:
		opw1=0xF1401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PCVTUW2H:
		opw1=0xF1401022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_PCVTH2SW:
		opw1=0xF1C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_PCVTH2UW:
		opw1=0xF1C01022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_RGB5PCKI8:
		opw1=0xF3001022U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_RGB5UPCKI8:
		opw1=0xF3401022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_RGB5MINMAX:
		opw1=0xE0001022U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_BNDCHKB:
		opw1=0x80001002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BNDCHKW:
		opw1=0x80401002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BNDCHKL:
		opw1=0x80801002U|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_BNDCHKQ:
		opw1=0x80C01002U|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MOV:
		crm=BGBCC_JX2_TryMapRegCn(ctx, rm);
		crn=BGBCC_JX2_TryMapRegCn(ctx, rn);
//		opw1=0xC0001002U|((rm&63)<<16)|((rn&63)<<6);

		if(BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) && (crn>0))
			{ opw1=0x92801002U|((rm&63)<<16)|((crn&63)<<6); }
		if(BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn) && (crm>0))
			{ opw1=0x92C01002U|((crm&63)<<16)|((rn&63)<<6); }

		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegReg(ctx, nmid, rm, rn);
		
		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_UpdateStat2RI(
	BGBCC_JX2_Context *ctx, int nmid, s64 imm)
{
	if(!ctx->is_simpass)
	{
#if 1
		ctx->stat_imm2ri_immtot++;
		if((imm&63)==imm)
			ctx->stat_imm2ri_imm6u++;
		if((imm|(~63))==imm)
			ctx->stat_imm2ri_imm6n++;
		if((imm&1023)==imm)
			ctx->stat_imm2ri_imm10u++;
		if((imm|(~1023))==imm)
			ctx->stat_imm2ri_imm10n++;
		if(((imm&1023)==imm) || ((imm|(~1023))==imm))
			ctx->stat_imm2ri_imm10un++;
#endif
	}

	return(0);
}

int BGBCC_JX2X3_UpdateStat3RI(
	BGBCC_JX2_Context *ctx, int nmid, s64 imm)
{
	if(!ctx->is_simpass)
	{
#if 1
		ctx->stat_imm3ri_immtot++;

		if((imm&31)==imm)
			ctx->stat_imm3ri_imm5u++;
		if((imm|(~31))==imm)
			ctx->stat_imm3ri_imm5n++;

		if((imm&511)==imm)
			ctx->stat_imm3ri_imm9u++;
		if((imm|(~511))==imm)
			ctx->stat_imm3ri_imm9n++;
		if(((imm&511)==imm) || ((imm|(~511))==imm))
			ctx->stat_imm3ri_imm9un++;

		if((imm&1023)==imm)
			ctx->stat_imm3ri_imm10u++;
		if((imm|(~1023))==imm)
			ctx->stat_imm3ri_imm10n++;
		if(((imm&1023)==imm) || ((imm|(~1023))==imm))
			ctx->stat_imm3ri_imm10un++;
#endif
	}

	return(0);
}

int BGBCC_JX2X3_UpdateStat2RIM(
	BGBCC_JX2_Context *ctx, int nmid, s64 imm)
{
	if(ctx->is_simpass)
		return(0);

	s64 immhi, imm1;
	u32 imm_f32, imm1_f32, imm2_f32;
	u16 imm_f16, imm1_f16, imm2_f16, imm3_f16, imm4_f16;
	int rt1, rt2;

	rt1=BGBCC_JX2_ConstConvDoubleToFloat(imm, &imm_f32);
	rt2=BGBCC_JX2_ConstConvFloatToHalf(imm_f32, &imm_f16);

	ctx->stat_const_masktot++;

	if((((imm>>12)&1023)<<12)==imm)
		ctx->stat_mask_imm10u_sh12++;
	if((((imm>>16)&1023)<<16)==imm)
		ctx->stat_mask_imm10u_sh16++;

	if((rt1>0) && imm)
	{
		ctx->stat_fp16_isfpa++;
		if(rt2>0)
		{
			ctx->stat_fp16_tot++;
		}
	}

	return(0);
}

int BGBCC_JX2X3_TryEncodeLoadImmReg(
	BGBCC_JX2_Context *ctx, s64 imm, int rn,
	s64 *ropw1, s64 *ropw2, s64 *ropw3)
{
	s64 opw1, opw2, opw3;
	s64 immhi, imm1;
	u32 imm_f32, imm1_f32, imm2_f32, imm_2xf16, imm_4xf8u;
	u32 imm_4xf8, imm_4xub, imm_f64dp;
	u16 imm_f16, imm1_f16, imm2_f16, imm3_f16, imm4_f16;
	int rt1, rt2, rt3, rt4, rt5, rt6, rt7;
	int i, j, k;

	BGBCC_JX2X3_UpdateStat2RIM(ctx, 0, imm);

	rt1=BGBCC_JX2_ConstConvDoubleToFloat(imm, &imm_f32);
	rt2=BGBCC_JX2_ConstConvFloatToHalf(imm_f32, &imm_f16);
	rt3=BGBCC_JX2_ConstConvPackedFloatToHalf2x(imm, &imm_2xf16);
	rt4=BGBCC_JX2_ConstConvV4HToV4FP8U(imm, &imm_4xf8u);
	rt5=BGBCC_JX2_ConstConvV4HToV4FP8(imm, &imm_4xf8);
	rt6=BGBCC_JX2_ConstConvRGBA64To32(imm, &imm_4xub);
	rt7=BGBCC_JX2_ConstConvDoublePack32(imm, &imm_f64dp);

	opw1=-1;
	opw2=-1;
	opw3=-1;

#if 0
	if((opw1<0) && (((imm&0x01FF)==imm) || ((imm|(~0x01FF))==imm)))
	{
		opw1=0x0000000AU|((rn&63)<<6)|((imm&0x3FF)<<22);
		if(!ctx->is_simpass)
			{	ctx->stat_const_imm10s++;	}
	}
#endif

	if((opw1<0) && ((imm&0xFFFF)==imm))
	{
		opw1=0x00000012U|((rn&63)<<6)|((imm&0xFFFF)<<16);

		if(!ctx->is_simpass)
		{
			ctx->stat_const_imm16++;
			ctx->stat_const_imm16u++;
		}
	}

	if((opw1<0) && ((imm|(~0xFFFF))==imm))
	{
		opw1=0x00001012U|((rn&63)<<6)|((imm&0xFFFF)<<16);

		if(!ctx->is_simpass)
		{
			ctx->stat_const_imm16++;
			ctx->stat_const_imm16n++;
		}
	}
	
	if(	(opw1<0) && 
		((imm&0xFFFF)==((imm>>16)&0xFFFF)) &&
		((imm&0xFFFF)==((imm>>32)&0xFFFF)) &&
		((imm&0xFFFF)==((imm>>48)&0xFFFF)) )
	{
		opw1=0x00004032U|((rn&63)<<6)|((imm&0xFFFF)<<16);

		if(!ctx->is_simpass)
		{
			ctx->stat_const_imm16++;
			ctx->stat_const_imm16sw++;
		}
	}
	
#if 1
	if((opw1<0) && (rt1>0) && (rt2>0))
	{
		opw1=0x00004012U|((rn&63)<<6)|((imm_f16&0xFFFFU)<<16);

		if(!ctx->is_simpass)
		{
			ctx->stat_const_imm16++;
			ctx->stat_const_imm16h++;
		}
	}
#endif

#if 1
	if((opw1<0) && BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
		!ctx->op_is_wex2)
	{
		immhi=(((s32)imm)>>12);
		imm1=immhi&0xFFFFF;
		if((immhi<<12)==imm)
//		if((imm&0x7FFFF000)==imm)
		{
			opw1=0x00000037U|((rn&31)<<7)|(imm1<<12);

			if(!ctx->is_simpass)
			{
//				ctx->stat_const_imm16++;
				ctx->stat_const_imm20lui++;
			}
		}
	}
#endif

	if(opw1<0)
	{
		BGBCC_JX2X3_CheckEncodeRIRJ_Imm10u(ctx, 0x0000000AU,
			BGBCC_SH_REG_RQ0, imm, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_imm33l++;
		}
	}

#if 0
	immhi=(imm>>32);
	if((opw1<0) && ((immhi<<32)==imm))
	{
		opw1=0x0000001EU|(immhi&0xFFFF0000U);
		opw2=0x00003032U|((rn&63)<<6)|((immhi&0xFFFF)<<16);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_imm32h++;
		}
	}
#endif

#if 0
	immhi=(imm>>32);
	if((opw1<0) && ((immhi<<32)==imm) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx, 0x88002022U,
			BGBCC_SH_REG_RQ0, (u32)immhi, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_imm32h++;
		}
	}
#endif

#if 1
	immhi=(imm>>32);
	if((opw1<0) && ((immhi<<32)==imm) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx, 0xD0006022U,
			BGBCC_SH_REG_RQ0,
			(u32)immhi, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_imm32h++;
		}
	}
#endif


#if 0
	immhi=imm_f32;
	if((opw1<0) && (rt1>0))
	{
		opw1=0x0000001EU|(immhi&0xFFFF0000U);
		opw2=0x00004012U|((rn&63)<<6)|((immhi&0xFFFF)<<16);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_f32++;
		}
	}
#endif

#if 1
	if((opw1<0) && (rt1>0) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeIRJ_Imm6I(ctx, 0xD0001002U,
			imm_f32, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_f32++;
		}
	}
#endif

#if 0
	immhi=imm_2xf16;
	if((opw1<0) && (rt3>0))
	{
		opw1=0x0000001EU|(immhi&0xFFFF0000U);
		opw2=0x00004032U|((rn&63)<<6)|((immhi&0xFFFF)<<16);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_2xf16++;
		}
	}
#endif

#if 1
	if((opw1<0) && (rt3>0) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeIRJ_Imm6I(ctx, 0xE3001002U,
			imm_2xf16, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_2xf16++;
		}
	}
#endif

#if 0
	immhi=imm_4xf8u;
	if((opw1<0) && (rt4>0))
	{
		opw1=0x0000001EU|(immhi&0xFFFF0000U);
		opw2=0x0000C032U|((rn&63)<<6)|((immhi&0xFFFF)<<16);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_4xf8++;
		}
	}
#endif

#if 1
	if((opw1<0) && (rt5>0) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeIRJ_Imm6I(ctx, 0xA0401002U,
			imm_4xf8, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_4xf8++;
		}
	}
#endif

#if 1
	if((opw1<0) && (rt6>0) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeIRJ_Imm6I(ctx, 0xE1401022U,
			imm_4xub, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_4xub++;
		}
	}
#endif

#if 0
	if((opw1<0) && (rt7>0) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeIRJ_Imm6I(ctx, 0xE1C01022U,
			imm_f64dp, rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_f64dp++;
		}
	}
#endif

#if 1
	if((opw1<0) && (rt7>0) && (ctx->has_fpim&1))
	{
		BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx, 0xD0006022U,
			BGBCC_SH_REG_RQ0,
			imm_f64dp|(~0xFFFFFFFFULL), rn, &opw1, &opw2);

		if(!ctx->is_simpass && (opw1>=0))
		{
			ctx->stat_const_jumbo64++;
			ctx->stat_const_jumbo64_f64dp++;
		}
	}
#endif

	if((opw1<0) && (ctx->has_jumbo&4) && !ctx->op_is_wex2)
	{
#if 0
		opw1=0x0000001AU|
			(((imm>>40)&0xFFFF)<<16)|
			(((imm>>56)&0x00FF)<< 8);
		opw2=0x0000001AU|(((imm>>16)&0xFFFF)<<16)|
			(((imm>>32)&0x00FF)<< 8);
		opw3=0x00000012U|
			((rn&63)<<6)|
			((imm&0xFFFF)<<16);
#endif

#if 1
		BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx, 0x0000000AU,
			0, imm, rn, &opw1, &opw2, &opw3);
#endif

		if(!ctx->is_simpass && (opw1>=0))
		{
#if 0
			k=((imm>>52)&2047)-1023;
			if((k<16) && (k>-16))
			{
				printf("Imm Miss: %016llX %.16f\n", imm, *(double *)(&imm));
			}else
			{
				printf("Imm Miss: %016llX\n", imm);
			}
#endif

			ctx->stat_const_jumbo96++;
			ctx->stat_const_jumbo96ph++;
		}
	}
	
	if(opw1<0)
	{
		opw3=-1;
	}

	*ropw1=opw1;
	*ropw2=opw2;
	*ropw3=opw3;
	return(opw1>0);
}

int BGBCC_JX2X3_TryEmitOpImmReg(
	BGBCC_JX2_Context *ctx, int nmid, s64 imm, int rn)
{
	s64 opw1, opw2, opw3;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	if(	(nmid==BGBCC_SH_NMID_CMPQEQ) ||
		(nmid==BGBCC_SH_NMID_CMPQGT) ||
		(nmid==BGBCC_SH_NMID_CMPQNE) ||
		(nmid==BGBCC_SH_NMID_CMPQGE) ||
		(nmid==BGBCC_SH_NMID_CMPQHI) ||
		(nmid==BGBCC_SH_NMID_CMPQHS) )
	{
		if(!(ctx->has_jcmp&16))
			return(0);
		return(BGBCC_JX2X3_TryEmitOpRegImmReg(
			ctx, nmid, rn, imm, BGBCC_SH_REG_RQ0));
	}

	if(	(nmid==BGBCC_SH_NMID_CMPEQ) ||
		(nmid==BGBCC_SH_NMID_CMPGT) ||
		(nmid==BGBCC_SH_NMID_CMPGE) ||
		(nmid==BGBCC_SH_NMID_CMPHI) ||
		(nmid==BGBCC_SH_NMID_CMPHS) )
	{
		if(!(ctx->has_jcmp&16))
			return(0);
		return(BGBCC_JX2X3_TryEmitOpRegImmReg(
			ctx, nmid, rn, imm, BGBCC_SH_REG_RQ0));
	}

#if 1
	if(	(nmid==BGBCC_SH_NMID_TST  ) ||
		(nmid==BGBCC_SH_NMID_TSTQ ) )
	{
		if(!(ctx->has_jcmp&16))
			return(0);
		return(BGBCC_JX2X3_TryEmitOpRegImmReg(
			ctx, BGBCC_SH_NMID_NTST, rn, imm, BGBCC_SH_REG_RQ0));
	}
	
	if(nmid==BGBCC_SH_NMID_NTST)
	{
		if(!(ctx->has_jcmp&16))
			return(0);
		return(BGBCC_JX2X3_TryEmitOpRegImmReg(
			ctx, BGBCC_SH_NMID_TSTQ, rn, imm, BGBCC_SH_REG_RQ0));
	}
#endif

	if((nmid==BGBCC_SH_NMID_XMOV) ||
		(nmid==BGBCC_SH_NMID_MOVX2))
	{
		if(ctx->has_alux&1)
		{
			if(((s32)imm)==imm)
			{
				return(BGBCC_JX2X3_TryEmitOpRegImmReg(
					ctx, BGBCC_SH_NMID_ADDX, BGBCC_SH_REG_RQ0, imm, rn));
			}
		}

		if(!ctx->emit_isprobe)
		{
			BGBCC_JX2RV_EmitOpImmReg(
				ctx, BGBCC_SH_NMID_MOV, imm, rn+0);
			BGBCC_JX2RV_EmitOpImmReg(
				ctx, BGBCC_SH_NMID_MOV, imm>>63, rn+1);
			return(1);
		}
	}

	opw1=-1;
	opw2=-1;
	opw3=-1;

	if(!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
		return(0);

//	if(BGBCC_JX2RV_CheckRegIsGPR(ctx, rn))
//		return(0);

	switch(nmid)
	{
	case BGBCC_SH_NMID_MOV:
	
		BGBCC_JX2X3_TryEncodeLoadImmReg(ctx, imm, rn, &opw1, &opw2, &opw3);
		if(opw1>0)
			break;

		if(!ctx->emit_isprobe)
		{
//			if(((imm>>16)==(s16)(imm>>16)) || ((imm>>16)==(u16)(imm>>16)))
			if(1)
			{
				BGBCC_JX2RV_EmitOpImmReg(
					ctx, BGBCC_SH_NMID_MOV, imm>>16, rn);
				BGBCC_JX2RV_EmitOpImmReg(
					ctx, BGBCC_SH_NMID_LDSH16, imm&0xFFFF, rn);
			}else
			{
				BGBCC_JX2RV_EmitOpImmReg(
					ctx, BGBCC_SH_NMID_MOV, imm>>32, rn);
				BGBCC_JX2RV_EmitOpImmReg(
					ctx, BGBCC_SH_NMID_LDSH32, imm&0xFFFFFFFFULL, rn);
			}
			return(1);
		}

		break;

#if 0
		if((imm&0xFFFF)==imm)
		{
			opw1=0x00000012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
			break;
		}
		if((imm|(~0xFFFF))==imm)
		{
			opw1=0x00001012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
			break;
		}
	
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10u(ctx, 0x0000000AU,
			BGBCC_SH_REG_RQ0, imm, rn, &opw1, &opw2)>0)
				break;
//		opw1=0x0000001EU|(imm&0xFFFF0000U);
//		opw2=0x00003012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
		break;
#endif
	case BGBCC_SH_NMID_LDSH16:
		if(((u16)imm)==imm)
		{
			opw1=0x00003012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
			break;
		}
		break;
	case BGBCC_SH_NMID_LDSH32:
//		break;

		if(((u32)imm)==imm)
		{
			opw1=0x0000001EU|(imm&0xFFFF0000U);
			opw2=0x00003012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
			break;
		}
		break;

	case BGBCC_SH_NMID_FLDCH:
		if(((u16)imm)==imm)
		{
			opw1=0x00004012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
			break;
		}
		break;
	case BGBCC_SH_NMID_PLDCSW:
		if(((u16)imm)==imm)
		{
			opw1=0x00004032U|((rn&63)<<6)|((imm&0xFFFF)<<16);
			break;
		}
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2X3_UpdateStat2RI(ctx, nmid, imm);

		BGBCC_JX2DA_EmitOpImmReg(ctx, nmid, imm, rn);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegImmReg(
	BGBCC_JX2_Context *ctx, int nmid, int rm, s64 imm, int rn)
{
	s64 opw1, opw2, opw3;
	u16 imm_f16;
	int isimm10u, isimm10n, isimm10s, isimm8s, isimm8u, isimm6u, isimm6s;
	int isimm16s, isimm17s, isimm5u, isimm12s;
	int isimm12rv, isimm9u, isimm9n, isimm_fp16, rt, nm1;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);
	
	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

//	rt=BGBCC_JX2_ConstConvDoubleToHalf(imm, &imm_f16);
//	isimm_fp16=(rt>0);

	opw1=-1;
	opw2=-1;
	opw3=-1;

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);

	if(rm==rn)
	{
		if(	(nmid==BGBCC_SH_NMID_LDSH16) ||
			(nmid==BGBCC_SH_NMID_LDSH32))
		{
			return(BGBCC_JX2X3_TryEmitOpImmReg(ctx, nmid, imm, rn));
		}
	}

	if(imm==0)
	{
		nm1=-1;
		if(nmid==BGBCC_SH_NMID_RSUB)
			nm1=BGBCC_SH_NMID_SUB;
		if(nmid==BGBCC_SH_NMID_RSUBSL)
			nm1=BGBCC_SH_NMID_SUBSL;
		if(nmid==BGBCC_SH_NMID_RSUBUL)
			nm1=BGBCC_SH_NMID_SUBUL;
		
		if(nm1>0)
		{
			return(BGBCC_JX2X3_TryEmitOpRegRegReg(ctx,
				nm1, BGBCC_SH_REG_ZZR, rm, rn));
		}
	}

	isimm9u=((imm&511)==imm);

	isimm12rv=(((s32)(imm<<20))>>20)==imm;
	if(isimm12rv)
	{
		if(	!BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) ||
			!BGBCC_JX2RV_CheckRegIsGPR(ctx, rn))
				isimm12rv=0;
	}

#if 0
	if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
		BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
		isimm12rv && !isimm9u &&
		!(ctx->op_is_wex2&4))
	{
		/* Check if we should reject and fall back to RV op */
		if(	(nmid==BGBCC_SH_NMID_ADD) ||
			(nmid==BGBCC_SH_NMID_SUB) ||
			(nmid==BGBCC_SH_NMID_AND) ||
			(nmid==BGBCC_SH_NMID_OR) ||
			(nmid==BGBCC_SH_NMID_XOR) ||
			(nmid==BGBCC_SH_NMID_ADDSL) ||
			(nmid==BGBCC_SH_NMID_SUBSL) ||
			0)
		{
			return(0);
		}
	}
#endif

	if(nmid==BGBCC_SH_NMID_SUB)
		{ imm=-imm; nmid=BGBCC_SH_NMID_ADD; }
	if(nmid==BGBCC_SH_NMID_SUBSL)
		{ imm=-imm; nmid=BGBCC_SH_NMID_ADDSL; }
	if(nmid==BGBCC_SH_NMID_SUBUL)
		{ imm=-imm; nmid=BGBCC_SH_NMID_ADDUL; }

	if(nmid==BGBCC_SH_NMID_SHAR)
		{ imm=-imm; nmid=BGBCC_SH_NMID_SHAD; }
	if(nmid==BGBCC_SH_NMID_SHARQ)
		{ imm=-imm; nmid=BGBCC_SH_NMID_SHADQ; }

	if(nmid==BGBCC_SH_NMID_SHLR)
		{ imm=-imm; nmid=BGBCC_SH_NMID_SHLD; }
	if(nmid==BGBCC_SH_NMID_SHLRQ)
		{ imm=-imm; nmid=BGBCC_SH_NMID_SHLDQ; }

	if((nmid==BGBCC_SH_NMID_CMPQGE) || (nmid==BGBCC_SH_NMID_CMPGE))
		{ imm=imm-1; nmid=BGBCC_SH_NMID_CMPQGT; }
	if(nmid==BGBCC_SH_NMID_CMPQLE)
		{ imm=imm+1; nmid=BGBCC_SH_NMID_CMPQLT; }

	if((nmid==BGBCC_SH_NMID_CMPQHS) || (nmid==BGBCC_SH_NMID_CMPHS))
		{ imm=imm-1; nmid=BGBCC_SH_NMID_CMPQHI; }

	isimm10u=0;
	isimm10n=0;
	isimm10s=0;

	isimm9u=0;
	isimm9n=0;

	isimm5u=0;
	isimm8s=0;
	isimm8u=0;
	isimm6u=0;
	isimm6s=0;
	isimm16s=0;
	isimm17s=0;
	
	if((imm&1023)==imm)		isimm10u=1;
	if((imm|(~1023))==imm)	isimm10n=1;
	if((((s32)(imm<<22))>>22)==imm)
		isimm10s=1;

	if((imm&511)==imm)		isimm9u=1;
	if((imm|(~511))==imm)	isimm9n=1;

	if((((s32)(imm<<24))>>24)==imm)
		isimm8s=1;

	if((imm&31)==imm)		isimm5u=1;
	if((imm&63)==imm)		isimm6u=1;
	if((((s32)(imm<<26))>>26)==imm)
		isimm6s=1;

	if(((s16)imm)==imm)
		isimm16s=1;
	if((((s32)(imm<<15))>>15)==imm)
		isimm17s=1;

	if((imm&255)==imm)
		isimm8u=1;


	switch(nmid)
	{
	case BGBCC_SH_NMID_ADD:
#if 0
		if(isimm10u)
		{
			opw1=0x0000000AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(isimm10n)
		{
			opw1=0x0000100AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif

#if 1
		if(isimm10s)
		{
			opw1=0x0000000AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif

		if(rm==rn)
		{
			if(isimm16s)
			{
				opw1=0x00002012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
				break;
			}
		}
		
		if((rm&63)==0)
		{
			if(isimm16s)
			{
				if(imm>=0)
				{
					opw1=0x00000012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
					break;
				}else
				{
					opw1=0x00001012U|((rn&63)<<6)|((imm&0xFFFF)<<16);
					break;
				}
			}

#if 0
			if((((s32)(imm&(~4095)))==imm) && ((rn&31)==(rn&63)))
			{
				/* happens to map to RV LUI encoding. */
				opw1=0x00000037|((rn&31)<<7)|(imm&0xFFFFF000ULL);
				break;
			}
#endif
		}

#if 0
		if(isimm12rv)
		{
			opw1=0x00000013|((rn&31)<<7)|((rm&31)<<15)|((imm&4095)<<20);
			break;
		}
#endif

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10uB(ctx, 0x0000000AU,
			rm, imm, rn, &opw1, &opw2, &opw3)>0)
				break;
		break;

	case BGBCC_SH_NMID_DMULS:
	case BGBCC_SH_NMID_MULL:
//		if(isimm10u)
//		{
//			opw1=0x0000200AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		}
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(ctx, 0x0000200AU,
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10u(ctx, 0x0000200AU,
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(ctx, 0x0000200AU,
			rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_DMULU:
//		opw1=0x0000202AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(ctx, 0x0000202AU,
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10u(ctx, 0x0000202AU,
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(ctx, 0x0000202AU,
			rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_ADDSL:

#if 0
//		if(isimm10u)
		if(isimm9u)
		{
			opw1=0x0000300AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
//		if(isimm10n)
		if(isimm9n)
		{
			opw1=0x0000400AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif

//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10u(ctx,
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(ctx,
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(ctx,
			0x0000300AU, rm, imm, rn, &opw1, &opw2)>0)
				break;

#if 0
		if(isimm6s)
		{
			opw1=0xC0009022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0xC0005002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
#endif

		break;

	case BGBCC_SH_NMID_ADDUL:
#if 0
//		if(isimm10u)
		if(isimm9u)
		{
			opw1=0x0000302AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(isimm9n)
		{
			opw1=0x0000402AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif

//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(ctx,
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(ctx,
			0x0000302AU, rm, imm, rn, &opw1, &opw2)>0)
				break;

//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
//			0xC0005022, rm, imm, rn, &opw1, &opw2)>0)
//				break;

		break;

	case BGBCC_SH_NMID_AND:
		if(imm==0xFFFF)
		{
			opw1=0xC2401022U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
	
#if 0
		if(isimm10s)
		{
			opw1=0x0000500AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10sB(ctx,
			0x0000500AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
				break;
		break;
	case BGBCC_SH_NMID_RSUB:
//	case BGBCC_SH_NMID_RSUBSL:
#if 0
		if(isimm10s)
		{
			opw1=0x0000502AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10sB(ctx,
			0x0000502AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
				break;
		break;

	case BGBCC_SH_NMID_RSUBSL:
#if 1
		if(isimm10s)
		{
			opw1=0x0000502AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
			0xC000502AU, rm, imm, rn, &opw1, &opw2, NULL)>0)
				break;
		break;
		
	case BGBCC_SH_NMID_RSUBUL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
			0x8000502AU, rm, imm, rn, &opw1, &opw2, NULL)>0)
				break;
		break;

#if 0
	case BGBCC_SH_NMID_MULSL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(ctx,
			0x0000200AU, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MULUL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10s(ctx,
			0x0000202AU, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
#endif

	case BGBCC_SH_NMID_OR:
#if 0
		if(isimm10u)
		{
			opw1=0x0000600AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(ctx,
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10sB(ctx,
			0x0000600AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
				break;
		break;
	case BGBCC_SH_NMID_SHADX:
		if(isimm8s)
		{
			opw1=0x0000602AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_XOR:
#if 0
		if(isimm10u)
		{
			opw1=0x0000700AU|((imm&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
#endif
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm9u(ctx,
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10sB(ctx,
			0x0000700AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
				break;
		break;
	case BGBCC_SH_NMID_SHLDX:
		if(isimm8s)
		{
			opw1=0x0000702AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;

	case BGBCC_SH_NMID_SHAD:
		if(isimm8s)
		{
			opw1=0x0000800AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_SHADQ:
		if(isimm8s)
		{
			opw1=0x0000802AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;

	case BGBCC_SH_NMID_PSHUFB:
		if(isimm8s || isimm8u)
		{
			opw1=0x4000800AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_PSHUFW:
//		if(isimm8s || isimm8u)
		if(isimm8u)
		{
			opw1=0x4000802AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if((imm>>16)==-1)
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
				0x4000802AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
					break;
		}
		break;

	case BGBCC_SH_NMID_PSHUFL:
	case BGBCC_SH_NMID_PSHUFXL:
		if(!(ctx->has_simdx2&2))
			break;

//		break;

//		if(isimm8s || isimm8u)
		if(isimm8u)
		{
			opw1=0x4000702AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if((imm>>16)==-1)
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
				0x4000702AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
					break;
		}
		break;

	case BGBCC_SH_NMID_SHLD:
		if(isimm8s)
		{
			opw1=0x0000900AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_SHLDQ:
		if(isimm8s)
		{
			opw1=0x0000902AU|((imm&255)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;

#if 0
	case BGBCC_SH_NMID_JMP:
		if(isimm10s)
		{
			opw1=0x0000602AU|(imm<<22)|((rm&63)<<16)|(0<<6);
			break;
		}
		break;
#endif

#if 1
	case BGBCC_SH_NMID_JSR:
//		if(((rm&63)<32) && ((rn&63)<32))
//			break;
	
		if(isimm10s && !(imm&3) && ((rn&63)<2))
//		if(isimm10s && !(imm&3) && !(rn&63))
//		if(!imm && !(rn&63))
		{
			opw1=0x0000602AU|((imm>>2)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
#endif

	case BGBCC_SH_NMID_MOVTT:
//		if(isimm6u)
		if(isimm5u)
		{
			opw1=0x10003022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}

		if(isimm17s && (imm>=0))
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm17sI(ctx,
				0x10003022U, rm, imm, rn, &opw1, &opw2)>0)
					break;
		}

		break;
	case BGBCC_SH_NMID_MULSW:
//		if(isimm6u)
		if(isimm6s)
		{
			opw1=0xE0005022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_MULUW:
//		if(isimm6u)
		if(isimm6s)
		{
			opw1=0xF0005022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_MACSL:
//		if(isimm6u)
		if(isimm6s)
		{
			opw1=0x00006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_MACUL:
//		if(isimm6u)
		if(isimm6s)
		{
			opw1=0x10006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_DMACSL:
//		if(isimm6u)
		if(isimm6s)
		{
			opw1=0x20006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;
	case BGBCC_SH_NMID_DMACUL:
//		if(isimm6u)
		if(isimm6s)
		{
			opw1=0x30006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		break;

	case BGBCC_SH_NMID_CMPQEQ:
	case BGBCC_SH_NMID_CMPEQ:
		if(isimm6s)
		{
			opw1=0x00009022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6s(ctx,
			0x00009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_CMPQGT:
	case BGBCC_SH_NMID_CMPGT:
		if(isimm6s)
		{
			opw1=0x10009022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6s(ctx,
			0x10009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_CMPQNE:
		if(isimm6s)
		{
			opw1=0x20009022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6s(ctx,
			0x20009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_CMPQLT:
		if(isimm6s)
		{
			opw1=0x30009022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6s(ctx,
			0x30009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_TST:
	case BGBCC_SH_NMID_TSTQ:
//		opw1=0x20008022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
//			0x20008022U, rm, imm, rn, &opw1, &opw2)>0)
			0x90009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_NTST:
//		opw1=0x10008022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
//			0x10008022U, rm, imm, rn, &opw1, &opw2)>0)
			0x80009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_CMPHI:
	case BGBCC_SH_NMID_CMPQHI:
//	case BGBCC_SH_NMID_CMPQGTU:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0xA0009022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_CMPHS:
	case BGBCC_SH_NMID_CMPQHS:
//		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
//			0xB0009022U, rm, imm, rn, &opw1, &opw2)>0)
//				break;
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0xA0009022U, rm, imm-1, rn, &opw1, &opw2)>0)
				break;

		break;

	case BGBCC_SH_NMID_CMPQLTU:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0xB0009022U, rm, imm+1, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_CMPQLEU:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0xB0009022U, rm, imm+0, rn, &opw1, &opw2)>0)
				break;
		break;

#if 0
	case BGBCC_SH_NMID_DIVSL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x40007002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_DIVUL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x40007022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MODSL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x50007002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MODUL:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x50007022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
#endif

	case BGBCC_SH_NMID_ADDX:
		if(!(ctx->has_alux&1))
			break;
		if(imm==0)
			{ opw1=0x00001022U|((rm&63)<<16)|((rn&63)<<6); break; }
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x00001022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_SUBX:
		if(!(ctx->has_alux&1))
			break;
		if(imm==0)
			{ opw1=0x00001022U|((rm&63)<<16)|((rn&63)<<6); break; }
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x00001022U, rm, -imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_ANDX:
		if(!(ctx->has_alux&1))
			break;
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x50001022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_ORX:
		if(!(ctx->has_alux&1))
			break;
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x50001022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_XORX:
		if(!(ctx->has_alux&1))
			break;
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm6I(ctx,
			0x50001022U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;


	case BGBCC_SH_NMID_FADD:
		if(ctx->has_fpim&1)
		{
			if((imm>0) && (imm<64))
			{
				opw1=0xD0006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
				break;
			}
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(ctx,
			0x80005002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
#if 1
		if((imm>>32) && ((imm>>32)!=-1) && (ctx->has_fpim&1))
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
//				0x0000102AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
				0x0000302AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
					break;
		}
#endif
		break;
	case BGBCC_SH_NMID_FSUB:
		if(ctx->has_fpim&1)
		{
			if((imm>0) && (imm<64))
			{
				opw1=0xE0006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
				break;
			}
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(ctx,
			0x90005002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
#if 1
		if((imm>>32) && ((imm>>32)!=-1) && (ctx->has_fpim&1))
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
//				0x0000102AU, rm, imm^0x8000000000000000LL,
				0x0000302AU, rm, imm^0x8000000000000000LL,
				rn, &opw1, &opw2, &opw3)>0)
					break;
		}
#endif
		break;
	case BGBCC_SH_NMID_FMUL:
		if(ctx->has_fpim&1)
		{
			if((imm>0) && (imm<64))
			{
				opw1=0xF0006022U|((imm&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
				break;
			}
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(ctx,
			0xA0005002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
#if 1
		if((imm>>32) && ((imm>>32)!=-1) && (ctx->has_fpim&1))
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
//				0x0000402AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
				0x0000300AU, rm, imm, rn, &opw1, &opw2, &opw3)>0)
					break;
		}
#endif
		break;

	case BGBCC_SH_NMID_FCMPEQ:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(ctx,
			0xD0009002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_FCMPLT:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(ctx,
			0xE0009002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_FCMPGE:
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm16fp(ctx,
			0xF0009002U, rm, imm, rn, &opw1, &opw2)>0)
				break;
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2X3_UpdateStat3RI(ctx, nmid, imm);

		BGBCC_JX2DA_EmitOpRegImmReg(ctx, nmid, rm, imm, rn);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpLdReg2Reg(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int ro, int rn)
{
	s64 opw1, opw2, opw3;
	int nm1;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	if(ro<4)
		return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	ro=BGBCC_JX2RV_NormalizeReg(ctx, ro);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	opw1=-1;
	opw2=-1;
	opw3=-1;

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, ro) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);

	if(ctx->has_ldop&1)
	{
		nm1=-1;
		switch(nmid)
		{
			case BGBCC_SH_NMID_ADD:
			case BGBCC_SH_NMID_ADDSL:
			case BGBCC_SH_NMID_ADDUL:
			case BGBCC_SH_NMID_SUB:
			case BGBCC_SH_NMID_SUBSL:
			case BGBCC_SH_NMID_SUBUL:
			case BGBCC_SH_NMID_RSUB:
			case BGBCC_SH_NMID_RSUBSL:
			case BGBCC_SH_NMID_RSUBUL:
			case BGBCC_SH_NMID_AND:
			case BGBCC_SH_NMID_ANDL:
			case BGBCC_SH_NMID_OR:
			case BGBCC_SH_NMID_ORL:
			case BGBCC_SH_NMID_XOR:
			case BGBCC_SH_NMID_XORL:
			case BGBCC_SH_NMID_SWAPL:
			case BGBCC_SH_NMID_SWAPQ:
			case BGBCC_SH_NMID_SWAPVL:
			case BGBCC_SH_NMID_SWAPVQ:
				nm1=nmid;
				break;
		}
		if(nm1>0)
		{
			return(BGBCC_JX2X3_TryEmitOpLdReg2DispReg(
				ctx, nmid, rm, ro, 0, rn));
		}
	}

	switch(nmid)
	{
	case BGBCC_SH_NMID_LEAB:
		opw1=0x40000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_LEAW:
		opw1=0x50000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_LEAL:
		opw1=0x60000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_LEAQ:
		opw1=0x70000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVB:
		opw1=0xC0000002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVUB:
		opw1=0xC0000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVW:
		opw1=0xD0000002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVUW:
		opw1=0xD0000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVL:
		opw1=0xE0000002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVUL:
	case BGBCC_SH_NMID_MOVDL:
		opw1=0xE0000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVQ:
		opw1=0xF0000002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVX2:
		opw1=0xC0004002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_LDTEX:
//		opw1=0xB0000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		opw1=0xF0000022U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;

	case BGBCC_SH_NMID_FMOVH:
		opw1=0xF0004002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	case BGBCC_SH_NMID_FMOVS:
		opw1=0xE0004002U|((ro&63)<<22)|((rm&63)<<16)|((rn&63)<<6);
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpLdReg2Reg(ctx, nmid, rm, ro, rn);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegStReg2(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int ro, int rn)
{
	s64 opw1, opw2, opw3;
	int nm1;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	if(ro<4)
		return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	ro=BGBCC_JX2RV_NormalizeReg(ctx, ro);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	opw1=-1;
	opw2=-1;
	opw3=-1;

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, ro) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);


	if(ctx->has_ldop&1)
	{
		nm1=-1;
		switch(nmid)
		{
			case BGBCC_SH_NMID_ADD:
			case BGBCC_SH_NMID_ADDSL:
			case BGBCC_SH_NMID_ADDUL:
			case BGBCC_SH_NMID_SUB:
			case BGBCC_SH_NMID_SUBSL:
			case BGBCC_SH_NMID_SUBUL:
			case BGBCC_SH_NMID_RSUB:
			case BGBCC_SH_NMID_RSUBSL:
			case BGBCC_SH_NMID_RSUBUL:
			case BGBCC_SH_NMID_AND:
			case BGBCC_SH_NMID_ANDL:
			case BGBCC_SH_NMID_OR:
			case BGBCC_SH_NMID_ORL:
			case BGBCC_SH_NMID_XOR:
			case BGBCC_SH_NMID_XORL:
			case BGBCC_SH_NMID_SWAPL:
			case BGBCC_SH_NMID_SWAPQ:
			case BGBCC_SH_NMID_SWAPVL:
			case BGBCC_SH_NMID_SWAPVQ:
				nm1=nmid;
				break;
		}
		if(nm1>0)
		{
			return(BGBCC_JX2X3_TryEmitOpRegStReg2Disp(
				ctx, nmid, rm, ro, rn, 0));
		}
	}

	switch(nmid)
	{
	case BGBCC_SH_NMID_MOVB:
	case BGBCC_SH_NMID_MOVUB:
		opw1=0x40000002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVW:
	case BGBCC_SH_NMID_MOVUW:
		opw1=0x50000002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVL:
	case BGBCC_SH_NMID_MOVUL:
	case BGBCC_SH_NMID_MOVDL:
		opw1=0x60000002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVQ:
		opw1=0x70000002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;

	case BGBCC_SH_NMID_MOVX2:
		opw1=0x40004002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;


	case BGBCC_SH_NMID_FMOVH:
		opw1=0x70004002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;

	case BGBCC_SH_NMID_FMOVS:
		opw1=0x60004002U|((ro&63)<<22)|((rn&63)<<16)|((rm&63)<<6);
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegStReg2(ctx, nmid, rm, ro, rn);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegStRegDisp(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int rn, s64 disp)
{
	s64 opw1, opw2, opw3;
	int disp10b, disp10w, disp10l, disp10q, isdisp12rv, isdisp9u, dispm;
	int nm1;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	opw1=-1;
	opw2=-1;
	opw3=-1;

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);

	isdisp9u=(disp&0x1F8)==disp;

#if 0
	isdisp12rv=(((s32)(disp<<20))>>20)==disp;
	if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
		BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
		isdisp12rv && !isdisp9u &&
		!(ctx->op_is_wex2&4))
	{
		/* Check if we should reject and fall back to RV op */
		return(0);
	}
#endif

	disp10b=((s32)((disp>>0)<<22))>>22;
	disp10w=((s32)((disp>>1)<<22))>>22;
	disp10l=((s32)((disp>>2)<<22))>>22;
	disp10q=((s32)((disp>>3)<<22))>>22;

	dispm=((disp&0xFE0)<<20)|((disp&31)<<7);

	if((nmid==BGBCC_SH_NMID_FMOVS) && ((rm&63)==0))
		nmid=BGBCC_SH_NMID_MOVL;
	if((nmid==BGBCC_SH_NMID_FMOVH) && ((rm&63)==0))
		nmid=BGBCC_SH_NMID_MOVW;


	if(ctx->has_ldop&1)
	{
		nm1=-1;
		switch(nmid)
		{
			case BGBCC_SH_NMID_ADD:
			case BGBCC_SH_NMID_ADDSL:
			case BGBCC_SH_NMID_ADDUL:
			case BGBCC_SH_NMID_SUB:
			case BGBCC_SH_NMID_SUBSL:
			case BGBCC_SH_NMID_SUBUL:
			case BGBCC_SH_NMID_RSUB:
			case BGBCC_SH_NMID_RSUBSL:
			case BGBCC_SH_NMID_RSUBUL:
			case BGBCC_SH_NMID_AND:
			case BGBCC_SH_NMID_ANDL:
			case BGBCC_SH_NMID_OR:
			case BGBCC_SH_NMID_ORL:
			case BGBCC_SH_NMID_XOR:
			case BGBCC_SH_NMID_XORL:
			case BGBCC_SH_NMID_SWAPL:
			case BGBCC_SH_NMID_SWAPQ:
			case BGBCC_SH_NMID_SWAPVL:
			case BGBCC_SH_NMID_SWAPVQ:
				nm1=nmid;
				break;
		}
		if(nm1>0)
		{
			return(BGBCC_JX2X3_TryEmitOpRegStReg2Disp(
				ctx, nmid, rm, 0, rn, disp));
		}
	}

	switch(nmid)
	{
	case BGBCC_SH_NMID_MOVB:
	case BGBCC_SH_NMID_MOVUB:
		if((disp10b<<0)==disp)
		{
			opw1=0x00000006U|((disp10b&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}

		if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
			BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
			(disp>=-2048) && (disp<2048) &&
			!(ctx->op_is_wex2&4)	)
		{
			opw1=0x00000023|((rn&31)<<15)|((rm&31)<<20)|dispm;
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00000006U, rn, disp, 0, rm, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_MOVW:
	case BGBCC_SH_NMID_MOVUW:
		if((disp10w<<1)==disp)
		{
			opw1=0x00001006U|((disp10w&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}

		if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
			BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
			(disp>=-2048) && (disp<2048) &&
			!(ctx->op_is_wex2&4)	)
		{
			opw1=0x00001023|((rn&31)<<15)|((rm&31)<<20)|dispm;
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00001006U, rn, disp, 1, rm, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_MOVL:
	case BGBCC_SH_NMID_MOVUL:
	case BGBCC_SH_NMID_MOVDL:
		if((disp10l<<2)==disp)
		{
			opw1=0x00002006U|((disp10l&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00002006U, rn, disp, 2, rm, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_MOVQ:
		if((disp10q<<3)==disp)
		{
			opw1=0x00003006U|((disp10q&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00003006U, rn, disp, 3, rm, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_MOVQ_DISP24:
		if(!(disp&7))
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
				0x00003006U, rn, disp>>3, rm, &opw1, &opw2, &opw3)>0)
					break;
		}
		break;

	case BGBCC_SH_NMID_MOVX2:
		if(rm&1)
			break;
		if((disp10q<<3)==disp)
		{
			opw1=0x00005026U|((disp10q&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00005026U, rn, disp, 3, rm, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_FMOVH:
		if((disp10w<<1)==disp)
		{
			opw1=0x00004026U|((disp10w&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00004026U, rn, disp, 1, rm, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_FMOVS:
		if((disp10l<<2)==disp)
		{
			opw1=0x00004006U|((disp10l&1023)<<22)|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00004006U, rn, disp, 2, rm, &opw1, &opw2)>0)
				break;
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegStRegDisp(ctx, nmid, rm, rn, disp);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpLdRegDispReg(BGBCC_JX2_Context *ctx,
	int nmid, int rm, s64 disp, int rn)
{
	s64 opw1, opw2, opw3;
	int disp10b, disp10w, disp10l, disp10q, isdisp12rv, isdisp9u, imm12;
	int nm1;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	opw1=-1;
	opw2=-1;
	opw3=-1;

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);

	isdisp9u=(disp&0x1F8)==disp;

#if 0
	isdisp12rv=(((s32)(disp<<20))>>20)==disp;
	if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
		BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
		isdisp12rv && !isdisp9u &&
		!(ctx->op_is_wex2&4))
	{
		/* Check if we should reject and fall back to RV op */
		return(0);
	}
#endif

	disp10b=((s32)((disp>>0)<<22))>>22;
	disp10w=((s32)((disp>>1)<<22))>>22;
	disp10l=((s32)((disp>>2)<<22))>>22;
	disp10q=((s32)((disp>>3)<<22))>>22;
	imm12=disp&0xFFF;

	if((nmid==BGBCC_SH_NMID_LEAB) && !(disp&1))
		nmid=BGBCC_SH_NMID_LEAW;
	if((nmid==BGBCC_SH_NMID_LEAW) && !(disp&3))
		nmid=BGBCC_SH_NMID_LEAL;
	if((nmid==BGBCC_SH_NMID_LEAL) && !(disp&7))
		nmid=BGBCC_SH_NMID_LEAQ;

	if(ctx->has_ldop&1)
	{
		nm1=-1;
		switch(nmid)
		{
			case BGBCC_SH_NMID_ADD:
			case BGBCC_SH_NMID_ADDSL:
			case BGBCC_SH_NMID_ADDUL:
			case BGBCC_SH_NMID_SUB:
			case BGBCC_SH_NMID_SUBSL:
			case BGBCC_SH_NMID_SUBUL:
			case BGBCC_SH_NMID_RSUB:
			case BGBCC_SH_NMID_RSUBSL:
			case BGBCC_SH_NMID_RSUBUL:
			case BGBCC_SH_NMID_AND:
			case BGBCC_SH_NMID_ANDL:
			case BGBCC_SH_NMID_OR:
			case BGBCC_SH_NMID_ORL:
			case BGBCC_SH_NMID_XOR:
			case BGBCC_SH_NMID_XORL:
			case BGBCC_SH_NMID_SWAPL:
			case BGBCC_SH_NMID_SWAPQ:
			case BGBCC_SH_NMID_SWAPVL:
			case BGBCC_SH_NMID_SWAPVQ:
				nm1=nmid;
				break;
		}
		if(nm1>0)
		{
			return(BGBCC_JX2X3_TryEmitOpLdReg2DispReg(
				ctx, nmid, rm, 0, disp, rn));
		}
	}

	switch(nmid)
	{
	case BGBCC_SH_NMID_LEAB:
		if((disp10b<<0)==disp)
		{
			opw1=0x00000026U|((disp10b&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00000026U, rm, disp, 0, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_LEAW:
		if((disp10w<<1)==disp)
		{
			opw1=0x00001026U|((disp10w&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00001026U, rm, disp, 1, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_LEAL:
		if((disp10l<<2)==disp)
		{
			opw1=0x00002026U|((disp10l&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00002026U, rm, disp, 2, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_LEAQ:
		if((disp10q<<3)==disp)
		{
			opw1=0x00003026U|((disp10q&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00003026U, rm, disp, 3, rn, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_MOVB:
		if((disp10b<<0)==disp)
		{
			opw1=0x00008006U|((disp10b&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}

		if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
			BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
			(disp>=-2048) && (disp<2048) &&
			!(ctx->op_is_wex2&4)	)
		{
			opw1=0x00000003|((rn&31)<<7)|((rm&31)<<15)|(imm12<<20);
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00008006U, rm, disp, 0, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MOVUB:
		if((disp10b<<0)==disp)
		{
			opw1=0x00008026U|((disp10b&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}

		if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
			BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
			(disp>=-2048) && (disp<2048) &&
			!(ctx->op_is_wex2&4)	)
		{
			opw1=0x00004003|((rn&31)<<7)|((rm&31)<<15)|(imm12<<20);
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00008026U, rm, disp, 0, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MOVW:
		if((disp10w<<1)==disp)
		{
			opw1=0x00009006U|((disp10w&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}

		if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
			BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
			(disp>=-2048) && (disp<2048) &&
			!(ctx->op_is_wex2&4)	)
		{
			opw1=0x00001003|((rn&31)<<7)|((rm&31)<<15)|(imm12<<20);
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00009006U, rm, disp, 1, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MOVUW:
		if((disp10w<<1)==disp)
		{
			opw1=0x00009026U|((disp10w&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}

		if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
			BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) &&
			(disp>=-2048) && (disp<2048) &&
			!(ctx->op_is_wex2&4)	)
		{
			opw1=0x00005003|((rn&31)<<7)|((rm&31)<<15)|(imm12<<20);
			break;
		}

		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00009026U, rm, disp, 1, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MOVL:
		if((disp10l<<2)==disp)
		{
			opw1=0x0000A006U|((disp10l&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x0000A006U, rm, disp, 2, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MOVUL:
	case BGBCC_SH_NMID_MOVDL:
		if((disp10l<<2)==disp)
		{
			opw1=0x0000A026U|((disp10l&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x0000A026U, rm, disp, 2, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_MOVQ:
		if((disp10q<<3)==disp)
		{
			opw1=0x0000B006U|((disp10q&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x0000B006U, rm, disp, 3, rn, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_MOVQ_DISP24:
		if(!(disp&7))
		{
			if(BGBCC_JX2X3_CheckEncodeRIRJ_Imm10I(ctx,
				0x0000B006U, rm, disp>>3, rn, &opw1, &opw2, &opw3)>0)
					break;
		}
		break;

	case BGBCC_SH_NMID_MOVX2:
		if(rn&1)
			break;
		if((disp10q<<3)==disp)
		{
			opw1=0x00007026U|((disp10q&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00007026U, rm, disp, 3, rn, &opw1, &opw2)>0)
				break;
		break;

	case BGBCC_SH_NMID_FMOVH:
		if((disp10w<<1)==disp)
		{
			opw1=0x00006026U|((disp10w&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00006026U, rm, disp, 1, rn, &opw1, &opw2)>0)
				break;
		break;
	case BGBCC_SH_NMID_FMOVS:
		if((disp10l<<2)==disp)
		{
			opw1=0x00006006U|((disp10l&1023)<<22)|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(BGBCC_JX2X3_CheckEncodeRIRJ_Disp10s(ctx,
			0x00006006U, rm, disp, 2, rn, &opw1, &opw2)>0)
				break;
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpLdRegDispReg(ctx, nmid, rm, disp, rn);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_CheckEncodeLd2RDRJ(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int sdu, int rm, int ro, int disp, int rn,
	int sc, int fixsc,
	s64 *ropw1, s64 *ropw2);

int BGBCC_JX2X3_TryEmitOpLdReg2DispReg(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int ro, int disp, int rn)
{
	s64 opw1, opw2, opw3, opw4, ex, rt, exw;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	if(!(ctx->has_ldop&1))
		return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	ro=BGBCC_JX2RV_NormalizeReg(ctx, ro);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	if((ro&63)==0)
	{
		rt=-1;
		switch(nmid)
		{
		case BGBCC_SH_NMID_LEAB:
		case BGBCC_SH_NMID_LEAW:
		case BGBCC_SH_NMID_LEAL:
		case BGBCC_SH_NMID_LEAQ:

		case BGBCC_SH_NMID_MOVB:
		case BGBCC_SH_NMID_MOVW:
		case BGBCC_SH_NMID_MOVL:
		case BGBCC_SH_NMID_MOVQ:

		case BGBCC_SH_NMID_MOVUB:
		case BGBCC_SH_NMID_MOVUW:
		case BGBCC_SH_NMID_MOVUL:

		case BGBCC_SH_NMID_MOVB_ST:
		case BGBCC_SH_NMID_MOVW_ST:
		case BGBCC_SH_NMID_MOVL_ST:
		case BGBCC_SH_NMID_MOVQ_ST:

			rt=1;
			break;
		}
		
		if(rt>0)
		{
			return(BGBCC_JX2X3_TryEmitOpLdRegDispReg(
				ctx, nmid, rm, disp, rn));
		}
	}


	if(disp==0)
	{
		rt=-1;
		switch(nmid)
		{
		case BGBCC_SH_NMID_LEAB:
		case BGBCC_SH_NMID_LEAW:
		case BGBCC_SH_NMID_LEAL:
		case BGBCC_SH_NMID_LEAQ:

		case BGBCC_SH_NMID_MOVB:
		case BGBCC_SH_NMID_MOVW:
		case BGBCC_SH_NMID_MOVL:
		case BGBCC_SH_NMID_MOVQ:

		case BGBCC_SH_NMID_MOVUB:
		case BGBCC_SH_NMID_MOVUW:
		case BGBCC_SH_NMID_MOVUL:

		case BGBCC_SH_NMID_MOVB_ST:
		case BGBCC_SH_NMID_MOVW_ST:
		case BGBCC_SH_NMID_MOVL_ST:
		case BGBCC_SH_NMID_MOVQ_ST:

			rt=1;
			break;
		}
		
		if(rt>0)
		{
			return(BGBCC_JX2X3_TryEmitOpLdReg2Reg(
				ctx, nmid, rm, ro, rn));
		}
	}

	if(	(nmid==BGBCC_SH_NMID_MOVB_ST) ||
		(nmid==BGBCC_SH_NMID_MOVW_ST) ||
		(nmid==BGBCC_SH_NMID_MOVL_ST) ||
		(nmid==BGBCC_SH_NMID_MOVQ_ST) )
	{
		return(BGBCC_JX2X3_TryEmitOpRegStReg2Disp(
			ctx, nmid, rn, ro, rm, disp));
	}

	opw1=-1;	opw2=-1;	opw3=-1;

	switch(nmid)
	{
	case BGBCC_SH_NMID_LEAB:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x40000022U, 0x0, rm, ro, disp, rn, 0, 0, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_LEAW:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x50000022U, 0x0, rm, ro, disp, rn, 1, 1, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_LEAL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x60000022U, 0x0, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_LEAQ:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x70000022U, 0x0, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_MOVB:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xC0000002U, 0x0, rm, ro, disp, rn, 0, 0, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVW:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xD0000002U, 0x0, rm, ro, disp, rn, 1, 1, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x0, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVQ:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000002U, 0x0, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_MOVUB:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xC0000022U, 0x0, rm, ro, disp, rn, 0, 0, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVUW:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xD0000022U, 0x0, rm, ro, disp, rn, 1, 1, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVUL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000022U, 0x0, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_MOVVL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x8, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVVQ:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000002U, 0x8, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_SWAPL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x1, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_SWAPQ:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000002U, 0x1, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_SWAPVL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x9, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_SWAPVQ:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000002U, 0x9, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_ADDSL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x2, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_ADDUL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000022U, 0x2, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_ADD:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000022U, 0x2, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_SUBSL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x3, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_SUBUL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000022U, 0x3, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_SUB:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000022U, 0x3, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_RSUBSL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x4, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_RSUBUL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000022U, 0x4, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_RSUB:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000022U, 0x4, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_ANDL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x5, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_AND:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000022U, 0x5, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_ORL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x6, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_OR:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000022U, 0x6, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_XORL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xE0000002U, 0x7, rm, ro, disp, rn, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_XOR:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0xF0000022U, 0x7, rm, ro, disp, rn, 3, 3, &opw1, &opw2);
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpLdReg2DispReg(ctx, nmid, rm, ro, disp, rn);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegStReg2Disp(
	BGBCC_JX2_Context *ctx, int nmid, int rm, int ro, int rn, int disp)
{
	s64 opw1, opw2, opw3, opw4, ex, exw, rt;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);


	if((ro&63)==0)
	{
		rt=-1;
		switch(nmid)
		{
		case BGBCC_SH_NMID_LEAB:
		case BGBCC_SH_NMID_LEAW:
		case BGBCC_SH_NMID_LEAL:
		case BGBCC_SH_NMID_LEAQ:

		case BGBCC_SH_NMID_MOVB:
		case BGBCC_SH_NMID_MOVW:
		case BGBCC_SH_NMID_MOVL:
		case BGBCC_SH_NMID_MOVQ:

		case BGBCC_SH_NMID_MOVUB:
		case BGBCC_SH_NMID_MOVUW:
		case BGBCC_SH_NMID_MOVUL:

		case BGBCC_SH_NMID_MOVB_ST:
		case BGBCC_SH_NMID_MOVW_ST:
		case BGBCC_SH_NMID_MOVL_ST:
		case BGBCC_SH_NMID_MOVQ_ST:

			rt=1;
			break;
		}
		
		if(rt>0)
		{
			return(BGBCC_JX2X3_TryEmitOpRegStRegDisp(
				ctx, nmid, rm, rn, disp));
		}
	}

	if(disp==0)
	{
		rt=-1;
		switch(nmid)
		{
		case BGBCC_SH_NMID_LEAB:
		case BGBCC_SH_NMID_LEAW:
		case BGBCC_SH_NMID_LEAL:
		case BGBCC_SH_NMID_LEAQ:

		case BGBCC_SH_NMID_MOVB:
		case BGBCC_SH_NMID_MOVW:
		case BGBCC_SH_NMID_MOVL:
		case BGBCC_SH_NMID_MOVQ:

		case BGBCC_SH_NMID_MOVUB:
		case BGBCC_SH_NMID_MOVUW:
		case BGBCC_SH_NMID_MOVUL:

		case BGBCC_SH_NMID_MOVB_ST:
		case BGBCC_SH_NMID_MOVW_ST:
		case BGBCC_SH_NMID_MOVL_ST:
		case BGBCC_SH_NMID_MOVQ_ST:

			rt=1;
			break;
		}
		
		if(rt>0)
		{
			return(BGBCC_JX2X3_TryEmitOpRegStReg2(
				ctx, nmid, rm, ro, rn));
		}
	}

	opw1=-1;	opw2=-1;	opw3=-1;

	switch(nmid)
	{
	case BGBCC_SH_NMID_MOVB:
	case BGBCC_SH_NMID_MOVUB:
	case BGBCC_SH_NMID_MOVB_ST:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x40000002U, 0x0, rn, ro, disp, rm, 0, 0, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVW:
	case BGBCC_SH_NMID_MOVUW:
	case BGBCC_SH_NMID_MOVW_ST:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x50000002U, 0x0, rn, ro, disp, rm, 1, 1, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVL:
	case BGBCC_SH_NMID_MOVUL:
	case BGBCC_SH_NMID_MOVL_ST:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x60000002U, 0x0, rn, ro, disp, rm, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVQ:
	case BGBCC_SH_NMID_MOVQ_ST:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x70000002U, 0x0, rn, ro, disp, rm, 3, 3, &opw1, &opw2);
		break;

	case BGBCC_SH_NMID_MOVVL:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x60000002U, 0x8, rn, ro, disp, rm, 2, 2, &opw1, &opw2);
		break;
	case BGBCC_SH_NMID_MOVVQ:
		BGBCC_JX2X3_CheckEncodeLd2RDRJ(ctx,
			0x70000002U, 0x8, rn, ro, disp, rm, 3, 3, &opw1, &opw2);
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegStReg2Disp(ctx, nmid, rm, ro, rn, disp);

		BGBCC_JX2X3_CheckRepack3(ctx, &opw1, &opw2, &opw3);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpRegRegLbl(BGBCC_JX2_Context *ctx,
	int nmid, int rm, int rn, int lbl)
{
	s64 opw1, opw2, opw3, opw4;
	int odr, ex, ex2, nowxi, exw, rlty, rlty2, rlty3, rt, isrvr;
	int i, j, k;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

//	return(0);

	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	opw1=-1;	opw2=-1;	opw3=-1;	opw4=-1;
	rlty=-1;	rlty2=-1;	rlty3=-1;

	if(	!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rm) ||
		!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
			return(0);

	isrvr=0;

#if 0
	if(	BGBCC_JX2RV_CheckRegIsGPR(ctx, rm) &&
		BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) )
			isrvr=1;
#endif

	switch(nmid)
	{
	case BGBCC_SH_NMID_BREQ:
	case BGBCC_SH_NMID_BREQL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00000063U|((rn&31)<<15)|((rm&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000F006U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080F026U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRNE:
	case BGBCC_SH_NMID_BRNEL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00001063U|((rn&31)<<15)|((rm&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000F026U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080F006U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRLT:
	case BGBCC_SH_NMID_BRLTL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00004063U|((rn&31)<<15)|((rm&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000D006U|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080D026U|((rn&63)<<16)|((rm&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGT:
	case BGBCC_SH_NMID_BRGTL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00004063U|((rm&31)<<15)|((rn&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000D006U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080D026U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;

	case BGBCC_SH_NMID_BRLE:
	case BGBCC_SH_NMID_BRLEL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00005063U|((rm&31)<<15)|((rn&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000D026U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080D006U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGE:
	case BGBCC_SH_NMID_BRGEL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00005063U|((rn&31)<<15)|((rm&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000D026U|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080D006U|((rn&63)<<16)|((rm&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;


	case BGBCC_SH_NMID_BRLTU:
	case BGBCC_SH_NMID_BRLTUL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00006063U|((rn&31)<<15)|((rm&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000E006U|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080E026U|((rn&63)<<16)|((rm&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGTU:
	case BGBCC_SH_NMID_BRGTUL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00006063U|((rm&31)<<15)|((rn&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000E006U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080E026U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRLEU:
	case BGBCC_SH_NMID_BRLEUL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00007063U|((rm&31)<<15)|((rn&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000E026U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080E006U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGEU:
	case BGBCC_SH_NMID_BRGEUL:
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			opw1=0x00007063U|((rn&31)<<15)|((rm&31)<<20);
			rlty=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000E026U|((rn&63)<<16)|((rm&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080E006U|((rn&63)<<16)|((rm&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;

//	case BGBCC_SH_NMID_BRTSTQ:
//	case BGBCC_SH_NMID_BRTSTL:
	case BGBCC_SH_NMID_BRTSTNQ:
	case BGBCC_SH_NMID_BRTSTNL:
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000C006U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080C026U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
//	case BGBCC_SH_NMID_BRTSTNQ:
//	case BGBCC_SH_NMID_BRTSTNL:
	case BGBCC_SH_NMID_BRTSTQ:
	case BGBCC_SH_NMID_BRTSTL:
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
			rlty=BGBCC_SH_RLC_RELW10_XG3;
			opw1=0x0000C026U|((rm&63)<<16)|((rn&63)<<6);
			break;
		}
		if(1)
		{
			opw1=0x0080C006U|((rm&63)<<16)|((rn&63)<<6);
#ifdef BGBCC_USE_RELW23_XG3
			rlty2=BGBCC_SH_RLC_RELW23_XG3;
			opw2=0x0000C002U;
#else
			rlty2=BGBCC_SH_RLC_RELW20_RVI;
			opw2=0x0000006FU;
#endif
			break;
		}
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegRegLbl(ctx, nmid, rm, rn, lbl);

		BGBCC_JX2X3_CheckRepack4(ctx, &opw1, &opw2, &opw3, &opw4);

		if(rlty>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty); }

		BGBCC_JX2_EmitOpDWord(ctx, opw1);

		if(rlty2>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty2); }
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);

		if(rlty3>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty3); }
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);

		if(opw4>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw4);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
	BGBCC_JX2_Context *ctx,
	s64 opwb, int rm, s64 imm, int disp, int shr,
	s64 *ropw1, s64 *ropw2);

int BGBCC_JX2X3_TryEmitOpImmRegLbl(BGBCC_JX2_Context *ctx,
	int nmid, s64 imm, int rn, int lbl)
{
	s64 opw1, opw2, opw3, opw4;
	int odr, ex, ex2, nowxi, exw, rlty, rlty2, rlty3, rt;
	int isrvr, isn6r0p, isn6r1p, isn6tr, isimm17s;
	int hit_d6, hit_d10;
	int imm6shl, isbtst;
	int i, j, k;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);
	if(!(ctx->has_rvzba&32))
		return(0);

	isimm17s=1;

	if(((s16)(imm>>1))!=(imm>>1))
		isimm17s=0;

//	if(((s16)(imm>>1))!=(imm>>1))
//		return(0);

//	return(0);

//	rm=BGBCC_JX2RV_NormalizeReg(ctx, rm);
	rn=BGBCC_JX2RV_NormalizeReg(ctx, rn);

	opw1=-1;	opw2=-1;	opw3=-1;	opw4=-1;
	rlty=-1;	rlty2=-1;	rlty3=-1;

	if(!BGBCC_JX2_EmitCheckRegExtGPR(ctx, rn))
		return(0);

	imm6shl=-1;
	if(!(imm&(imm-1)))
	{
		for(i=0; i<64; i++)
			if(imm==(1ULL<<i))
				{ imm6shl=i; break; }
	}

	isrvr=0;
	isn6r0p=0;
	isn6r1p=0;
	isn6tr=0;
	isbtst=0;

	if(!ctx->is_simpass)
	{
		switch(nmid)
		{
		case BGBCC_SH_NMID_BRGEU:
		case BGBCC_SH_NMID_BRGEUL:
			if(imm==4)
			{
				k=-1;
			}
			break;

		case BGBCC_SH_NMID_BRTSTNQ:
		case BGBCC_SH_NMID_BRTSTNL:
			isbtst=1;
			break;
		case BGBCC_SH_NMID_BRTSTQ:
		case BGBCC_SH_NMID_BRTSTL:
			isbtst=1;
			break;

		default:
			break;
		}
	}

#if 1
	if(BGBCC_JX2RV_CheckRegIsGPR(ctx, rn) && isimm17s)
		isrvr=1;
#endif

	if(!ctx->is_simpass)
		{ ctx->stat_immreglbl_tot++; }

	hit_d6=BGBCC_JX2_EmitCheckAutoLabelNear6_X3(ctx, lbl, nmid)>0;
	hit_d10=BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid)>0;

	if(((imm<32) && (imm>=(-33))) || ((imm6shl>=0) && isbtst))
	{
		if(hit_d6)
		{
			if((imm<32) && (imm>=(-32)))
				isn6r0p=1;
			if((imm<31) && (imm>(-33)))
				isn6r1p=1;
//			if(imm6shl>=0)
//				isn6tr=1;
		}else
		{
			if(!ctx->is_simpass)
			{
				ctx->stat_immreglbl_miss_d6++;
				if(!hit_d10)
					ctx->stat_immreglbl_miss_d10++;
			}
		}
	}else
	{
		if(!ctx->is_simpass)
		{
			ctx->stat_immreglbl_miss_i6++;
			if(!isimm17s)
				ctx->stat_immreglbl_miss_i17++;

			if(!hit_d6)
				ctx->stat_immreglbl_miss_d6++;
			if(!hit_d10)
				ctx->stat_immreglbl_miss_d10++;
		}
	}
	
	if(!ctx->is_simpass)
	{
		if(hit_d6 &&
			((imm6shl>=0) && isbtst) &&
			!((imm<32) && (imm>=(-33)))
			)
		{
			ctx->stat_immreglbl_miss_hbsi++;
		}
	}
	
	switch(nmid)
	{
	case BGBCC_SH_NMID_BREQ:
	case BGBCC_SH_NMID_BREQL:
		if(isn6r0p)
		{
			opw1=0xB0000002|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000F006U|((rm&63)<<16)|((rn&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000F006U, rn, imm, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm, 4,
				0x00000063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;
	case BGBCC_SH_NMID_BRNE:
	case BGBCC_SH_NMID_BRNEL:
		if(isn6r0p)
		{
			opw1=0xB0000022|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000F026U|((rm&63)<<16)|((rn&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000F026U, rn, imm, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm, 4,
				0x00001063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;

	case BGBCC_SH_NMID_BRLT:
	case BGBCC_SH_NMID_BRLTL:
//		if(0)
		if(isn6r0p)
		{
			opw1=0x90000002|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000D006U|((rn&63)<<16)|((rm&63)<<6);

#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000D006U, rn, imm, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm, 4,
				0x00004063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGT:
	case BGBCC_SH_NMID_BRGTL:
//		if(0)
		if(isn6r1p)
		{
			opw1=0x90000022|
				((rn&63)<<16)|
				(((imm+1)&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000D006U|((rm&63)<<16)|((rn&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000D026U, rn, imm+1, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm+1, 4,
				0x00005063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;

	case BGBCC_SH_NMID_BRLE:
	case BGBCC_SH_NMID_BRLEL:
//		if(0)
		if(isn6r1p)
		{
			opw1=0x90000002|
				((rn&63)<<16)|
				(((imm+1)&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000D026U|((rm&63)<<16)|((rn&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000D006U, rn, imm+1, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm+1, 4,
				0x00004063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGE:
	case BGBCC_SH_NMID_BRGEL:
//		if(0)
		if(isn6r0p)
		{
			opw1=0x90000022|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000D026U|((rn&63)<<16)|((rm&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000D026U, rn, imm+0, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm, 4,
				0x00005063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;


	case BGBCC_SH_NMID_BRLTU:
	case BGBCC_SH_NMID_BRLTUL:
//		if(0)
		if(isn6r0p)
		{
			opw1=0xA0000002|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000E006U|((rn&63)<<16)|((rm&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000E006U, rn, imm, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm, 4,
				0x00006063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGTU:
	case BGBCC_SH_NMID_BRGTUL:
//		if(0)
		if(isn6r1p)
		{
			opw1=0xA0000022|
				((rn&63)<<16)|
				(((imm+1)&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000E006U|((rm&63)<<16)|((rn&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000E026U, rn, imm+1, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm+1, 4,
				0x00007063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;
	case BGBCC_SH_NMID_BRLEU:
	case BGBCC_SH_NMID_BRLEUL:
//		if(0)
		if(isn6r1p)
		{
			opw1=0xA0000002|
				((rn&63)<<16)|
				(((imm+1)&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000E026U|((rm&63)<<16)|((rn&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000E006U, rn, imm+1, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm+1, 4,
				0x00006063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;
	case BGBCC_SH_NMID_BRGEU:
	case BGBCC_SH_NMID_BRGEUL:
//		if(0)
		if(isn6r0p)
		{
			opw1=0xA0000022|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000E026U|((rn&63)<<16)|((rm&63)<<6);
#if 1
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000E026U, rn, imm+0, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		if(isrvr && BGBCC_JX2_EmitCheckAutoLabelNear12B(ctx, lbl, nmid))
		{
			BGBCC_JX2RV_TryEncJumboSubOpXRegImmRoXReg(
				ctx, rn, imm, 4,
				0x00007063, 0, &opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW12_RVI;
			break;
		}
		break;

//	case BGBCC_SH_NMID_BRTSTQ:
//	case BGBCC_SH_NMID_BRTSTL:
	case BGBCC_SH_NMID_BRTSTNQ:
	case BGBCC_SH_NMID_BRTSTNL:
//		if(0)
		if(isn6r0p)
		{
			opw1=0x80000002|
//			opw1=0x80000022|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(isn6tr)
		{
			opw1=0x00000002|
				((rn&63)<<16)|
				(((imm6shl+0)&63)<<6);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
#if 1
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000C006U|((rm&63)<<16)|((rn&63)<<6);
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000C006U, rn, imm, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		break;
//	case BGBCC_SH_NMID_BRTSTNQ:
//	case BGBCC_SH_NMID_BRTSTNL:
	case BGBCC_SH_NMID_BRTSTQ:
	case BGBCC_SH_NMID_BRTSTL:
//		if(0)
		if(isn6r0p)
		{
			opw1=0x80000022|
//			opw1=0x80000002|
				((rn&63)<<16)|
				((imm&63)<<6)|
				(0<<22);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(isn6tr)
		{
			opw1=0x00000022|
				((rn&63)<<16)|
				(((imm6shl+0)&63)<<6);
			rlty=BGBCC_SH_RLC_RELW6_XG3;
			break;
		}
		if(!isimm17s)
			break;
		if(BGBCC_JX2_EmitCheckAutoLabelNear10(ctx, lbl, nmid))
		{
#if 1
//			rlty=BGBCC_SH_RLC_RELW10_XG3;
//			opw1=0x0000C026U|((rm&63)<<16)|((rn&63)<<6);
			BGBCC_JX2X3_CheckEncodeRIDJ_Imm17sDisp10sI(
				ctx, 0x0000C026U, rn, imm, 4, 2,
				&opw1, &opw2);
			rlty2=BGBCC_SH_RLC_RELW10_XG3;
#endif
			break;
		}
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpImmRegLbl(ctx, nmid, imm, rn, lbl);

		BGBCC_JX2X3_CheckRepack4(ctx, &opw1, &opw2, &opw3, &opw4);

		if(rlty>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty); }

		BGBCC_JX2_EmitOpDWord(ctx, opw1);

		if(rlty2>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty2); }
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);

		if(rlty3>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty3); }
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);

		if(opw4>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw4);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpLabel(BGBCC_JX2_Context *ctx, int nmid, int lbl)
{
	s64 opw1, opw2, opw3, opw4;
	int odr, ex, ex2, nowxi, exw, rlty, rlty2, rlty3, rt, isrvr;
	int i, j, k;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

//	return(0);

	opw1=-1;	opw2=-1;
	opw3=-1;	opw4=-1;
	rlty=-1;	rlty2=-1;	rlty3=-1;

	switch(nmid)
	{
#ifdef BGBCC_USE_RELW23_XG3
	case BGBCC_SH_NMID_BRA:
		rlty=BGBCC_SH_RLC_RELW23_XG3;
		opw1=0x0000C002U;
		break;
	case BGBCC_SH_NMID_BSR:
		rlty=BGBCC_SH_RLC_RELW23_XG3;
		opw1=0x0000D002U;
		break;
#endif

	case BGBCC_SH_NMID_BRA8B:
		rlty=BGBCC_SH_RLC_RELW23_XG3;
		opw1=0x0000C002U;
		opw2=0x0000000AU;

//		rlty=BGBCC_SH_RLC_RELW33_XG3;
//		opw1=0x0000001AU;
//		opw2=0x0000602AU;
		break;
#if 0
	case BGBCC_SH_NMID_BSR8B:
		rlty=BGBCC_SH_RLC_RELW33_XG3;
		opw1=0x0000001AU;
		opw2=0x0000606AU;
		break;
#endif
	}


	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpLabel(ctx, nmid, lbl);

		BGBCC_JX2X3_CheckRepack4(ctx, &opw1, &opw2, &opw3, &opw4);

		if(rlty>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty); }

		BGBCC_JX2_EmitOpDWord(ctx, opw1);

		if(rlty2>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty2); }
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);

		if(rlty3>0)
			{ BGBCC_JX2_EmitRelocTy(ctx, lbl, rlty3); }
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);

		if(opw4>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw4);
		return(1);
	}

	return(0);
}


int BGBCC_JX2X3_TryEmitOpRegRegImmReg(
	BGBCC_JX2_Context *ctx, int nmid, int rs, int rt, int imm, int rn)
{
	s64 opw1, opw2, opw3, opw4;
	int odr, ex, ex2, nowxi, exw, rlty, rlty2, rlty3, isrvr;
	int i, j, k;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

//	return(0);

	opw1=-1;	opw2=-1;
	opw3=-1;	opw4=-1;
	rlty=-1;	rlty2=-1;	rlty3=-1;


	switch(nmid)
	{
	case BGBCC_SH_NMID_BITMOV:
		BGBCC_JX2X3_CheckEncodeRRIRJ_Imm24s(ctx,
			0x30002002, rs, rt, imm, rn,
			&opw1, &opw2);
		break;
	case BGBCC_SH_NMID_BITMOVX:
		BGBCC_JX2X3_CheckEncodeRRIRJ_Imm24s(ctx,
			0x30002022, rs, rt, imm, rn,
			&opw1, &opw2);
		break;

	case BGBCC_SH_NMID_BITMOVS:
		BGBCC_JX2X3_CheckEncodeRRIRJ_Imm24s(ctx,
			0x20002002, rs, rt, imm, rn,
			&opw1, &opw2);
		break;
	case BGBCC_SH_NMID_BITMOVSX:
		BGBCC_JX2X3_CheckEncodeRRIRJ_Imm24s(ctx,
			0x20002022, rs, rt, imm, rn,
			&opw1, &opw2);
		break;
	}


	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpRegRegImmReg(ctx, nmid, rs, rt, imm, rn);

		BGBCC_JX2X3_CheckRepack4(ctx, &opw1, &opw2, &opw3, &opw4);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);

		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);

		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);

		if(opw4>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw4);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpNone(BGBCC_JX2_Context *ctx, int nmid)
{
	s64 opw1, opw2, opw3, opw4;
	int odr, ex, ex2, nowxi, exw, rlty, rlty2, rlty3, isrvr;
	int i, j, k;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	if(nmid==BGBCC_SH_NMID_CLRT)
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(ctx, BGBCC_SH_NMID_CMPQNE,
			BGBCC_SH_REG_ZZR, BGBCC_SH_REG_ZZR, BGBCC_SH_REG_ZZR));

	if(nmid==BGBCC_SH_NMID_SETT)
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(ctx, BGBCC_SH_NMID_CMPQEQ,
			BGBCC_SH_REG_ZZR, BGBCC_SH_REG_ZZR, BGBCC_SH_REG_ZZR));

	if(nmid==BGBCC_SH_NMID_BRK)
	{
		return(BGBCC_JX2X3_TryEmitOpImmReg(ctx,
			BGBCC_SH_NMID_FLDCH, 0, BGBCC_SH_REG_RQ2));
	}

	if(	(nmid==BGBCC_SH_NMID_NOP) ||
		(nmid==BGBCC_SH_NMID_NOP4B))
	{
//		return(BGBCC_JX2X3_TryEmitOpRegRegReg(ctx,
//			BGBCC_SH_NMID_ADD,
//			BGBCC_SH_REG_RQ0, BGBCC_SH_REG_RQ0, BGBCC_SH_REG_RQ0));
		return(BGBCC_JX2X3_TryEmitOpRegRegReg(ctx,
			BGBCC_SH_NMID_SHADQ,
			BGBCC_SH_REG_RQ0, BGBCC_SH_REG_RQ0, BGBCC_SH_REG_RQ0));
	}

	opw1=-1;	opw2=-1;
	opw3=-1;	opw4=-1;
	rlty=-1;	rlty2=-1;	rlty3=-1;


	switch(nmid)
	{
	case BGBCC_SH_NMID_LDTLB:
		opw1=0x000033C2;
		break;
	case BGBCC_SH_NMID_LDACL:
		opw1=0x00803102;
		break;
	case BGBCC_SH_NMID_INVTLB:
		opw1=0x008033C2;
		break;
	}

	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpNone(ctx, nmid);

		BGBCC_JX2X3_CheckRepack4(ctx, &opw1, &opw2, &opw3, &opw4);
		BGBCC_JX2_EmitOpDWord(ctx, opw1);
		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);
		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);
		if(opw4>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw4);
		return(1);
	}

	return(0);
}

int BGBCC_JX2X3_TryEmitOpReg(BGBCC_JX2_Context *ctx, int nmid, int reg)
{
	s64 opw1, opw2, opw3, opw4;
	int odr, ex, ex2, nowxi, exw, rlty, rlty2, rlty3, isrvr;
	int i, j, k;

	if(!(ctx->emit_riscv&0x11) || !(ctx->emit_riscv&0x22))
		return(0);

	if(	(nmid==BGBCC_SH_NMID_EXTSB) ||
		(nmid==BGBCC_SH_NMID_EXTUB) ||
		(nmid==BGBCC_SH_NMID_EXTSW) ||
		(nmid==BGBCC_SH_NMID_EXTUW) ||
		(nmid==BGBCC_SH_NMID_EXTSL) ||
		(nmid==BGBCC_SH_NMID_EXTUL) )
	{
		return(BGBCC_JX2X3_TryEmitOpRegReg(
			ctx, nmid, reg, reg));
	}

//	return(0);

	opw1=-1;	opw2=-1;
	opw3=-1;	opw4=-1;
	rlty=-1;	rlty2=-1;	rlty3=-1;


	switch(nmid)
	{
	case BGBCC_SH_NMID_MOVT:
		opw1=0x00000008U|(1<<22)|((reg&63)<<6);
		opw2=0x00000009U|(0<<22)|((reg&63)<<6);
		break;
	case BGBCC_SH_NMID_MOVNT:
		opw1=0x00000008U|(0<<22)|((reg&63)<<6);
		opw2=0x00000009U|(1<<22)|((reg&63)<<6);
		break;

	case BGBCC_SH_NMID_INVIC:
		opw1=0x004C3002U|(1<<22)|((reg&63)<<6);
		break;
	case BGBCC_SH_NMID_INVDC:
		opw1=0x004D3002U|(1<<22)|((reg&63)<<6);
		break;
	}


	if(opw1>0)
	{
		if(ctx->emit_isprobe)
			return(1);

		BGBCC_JX2DA_EmitOpReg(ctx, nmid, reg);

		BGBCC_JX2X3_CheckRepack4(ctx, &opw1, &opw2, &opw3, &opw4);

		BGBCC_JX2_EmitOpDWord(ctx, opw1);

		if(opw2>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw2);

		if(opw3>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw3);

		if(opw4>0)
			BGBCC_JX2_EmitOpDWord(ctx, opw4);
		return(1);
	}

	return(0);
}
