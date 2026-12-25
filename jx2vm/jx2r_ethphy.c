u16 bjx2_getu16be(byte *ptr)
{
	return((ptr[0]<<8)|ptr[1]);
}

u32 bjx2_getu32be(byte *ptr)
{
	return((ptr[0]<<24)|(ptr[1]<<16)|(ptr[2]<<8)|ptr[3]);
}

u64 bjx2_getu48be(byte *ptr)
{
	u64 tv;
	tv=ptr[0];
	tv=(tv<<8)|ptr[1];
	tv=(tv<<8)|ptr[2];
	tv=(tv<<8)|ptr[3];
	tv=(tv<<8)|ptr[4];
	tv=(tv<<8)|ptr[5];
	return(tv);
}

u64 bjx2_getu64be(byte *ptr)
{
	u64 tv;
	tv=ptr[0];
	tv=(tv<<8)|ptr[1];
	tv=(tv<<8)|ptr[2];
	tv=(tv<<8)|ptr[3];
	tv=(tv<<8)|ptr[4];
	tv=(tv<<8)|ptr[5];
	tv=(tv<<8)|ptr[6];
	tv=(tv<<8)|ptr[7];
	return(tv);
}

void bjx2_setu16be(byte *ptr, u16 val)
{
	ptr[0]=val>>8;
	ptr[1]=val>>0;
}

void bjx2_setu32be(byte *ptr, u32 val)
{
	ptr[0]=val>>24;
	ptr[1]=val>>16;
	ptr[2]=val>> 8;
	ptr[3]=val>> 0;
}

void bjx2_setu48be(byte *ptr, u64 val)
{
	ptr[0]=val>>40;
	ptr[1]=val>>32;
	ptr[2]=val>>24;
	ptr[3]=val>>16;
	ptr[4]=val>> 8;
	ptr[5]=val>> 0;
}

void bjx2_setu64be(byte *ptr, u64 val)
{
	ptr[0]=val>>56;
	ptr[1]=val>>48;
	ptr[2]=val>>40;
	ptr[3]=val>>32;
	ptr[4]=val>>24;
	ptr[5]=val>>16;
	ptr[6]=val>> 8;
	ptr[7]=val>> 0;
}

static const u64 bjx2_eth_dummymac=0x12345678ABCDULL;
static const u64 bjx2_eth_dummy_hostv4 =0xC0A88001;	//192.168.128.1
static const u64 bjx2_eth_dummy_hostmsk=0xFFFFFF00;	//255.255.255.0

#if 1
u64 bjx2_eth_rxbuf[512];
u64 bjx2_eth_txbuf[512];
u16 bjx2_eth_rxpos_s;
u16 bjx2_eth_txpos_s;
u16 bjx2_eth_rxpos_e;
u16 bjx2_eth_txpos_e;
#endif

u32 bjx2_eth_runcrc;

BJX2_IpNetSocket *BJX2_VNetAllocSocket(BJX2_Context *ctx)
{
	BJX2_IpNetSocket *tmp;
	
	tmp=ctx->vm_socket_free;
	if(tmp)
	{
		ctx->vm_socket_free=tmp->next;
		memset(tmp, 0, sizeof(BJX2_IpNetSocket));
		return(tmp);
	}
	
	tmp=malloc(sizeof(BJX2_IpNetSocket));
	memset(tmp, 0, sizeof(BJX2_IpNetSocket));
	return(tmp);
}

BJX2_IpNetPacket *BJX2_VNetAllocPacket(BJX2_Context *ctx, int dsz)
{
	BJX2_IpNetPacket *tmp;
	
	tmp=ctx->vm_packet_free;
	if(tmp)
	{
		ctx->vm_packet_free=tmp->next;
		memset(tmp, 0, sizeof(BJX2_IpNetPacket));
		tmp->data=tmp->fixdata;
		tmp->dlen=dsz;
		if(dsz>640)
			tmp->data=malloc(dsz);
		return(tmp);
	}
	
	tmp=malloc(sizeof(BJX2_IpNetPacket));
	memset(tmp, 0, sizeof(BJX2_IpNetPacket));
	tmp->data=tmp->fixdata;
	tmp->dlen=dsz;
	if(dsz>640)
		tmp->data=malloc(dsz);
	return(tmp);
}

BJX2_IpNetSocket *BJX2_VNetLookupSocket(
	BJX2_Context *ctx,
	u64 addr_src_lo, u64 addr_src_hi,
	u64 addr_dst_lo, u64 addr_dst_hi,
	int port_src, int port_dst,
	int proto)
{
	BJX2_IpNetSocket *cur;
	int nope;
	
	cur=ctx->vm_socket;
	while(cur)
	{
		nope=0;
		if(cur->proto!=proto)
			nope=1;
		if(cur->port_src!=port_src)
			nope=1;		

		if(cur->port_dst!=port_dst)
		{
			if(cur->port_dst || port_dst)
				nope=1;
		}

		if(	(cur->addr_src_lo!=addr_src_lo) ||
			(cur->addr_src_hi!=addr_src_hi) )
				nope=1;

		if(	(cur->addr_dst_lo!=addr_dst_lo) ||
			(cur->addr_dst_hi!=addr_dst_hi) )
		{
			if(cur->addr_dst_lo || cur->addr_dst_hi)
				nope=1;
			if(addr_dst_lo || addr_dst_hi)
				nope=1;
		}
		if(!nope)
			return(cur);		
		cur=cur->next;
	}
	return(NULL);
}

BJX2_IpNetSocket *BJX2_VNetLookupSocket_UDPv4(
	BJX2_Context *ctx,
	u32 addr_src, u32 addr_dst,
	int port_src, int port_dst)
{
	BJX2_IpNetSocket *cur;
	
	cur=BJX2_VNetLookupSocket(ctx, addr_src, 0, addr_dst, 0,
		port_src, port_dst, BJX2_IPPROTO_UDPV4);
	return(cur);
}

BJX2_IpNetSocket *BJX2_VNetLookupSocket_TCPv4(
	BJX2_Context *ctx,
	u32 addr_src, u32 addr_dst,
	int port_src, int port_dst)
{
	BJX2_IpNetSocket *cur;
	
	cur=BJX2_VNetLookupSocket(ctx, addr_src, 0, addr_dst, 0,
		port_src, port_dst, BJX2_IPPROTO_TCPV4);
	return(cur);
}

void BJX2_MemEthPhy_VmCrcUpdateBit(
	BJX2_Context *ctx, int val)
{
	int fb;
	fb=(bjx2_eth_runcrc&1)^(val&1);
	bjx2_eth_runcrc=(bjx2_eth_runcrc>>1);
	if(fb)
		bjx2_eth_runcrc^=0xEDB88320;
}

void BJX2_MemEthPhy_VmCrcUpdateByte(
	BJX2_Context *ctx, int val)
{
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>0)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>1)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>2)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>3)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>4)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>5)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>6)&1);
	BJX2_MemEthPhy_VmCrcUpdateBit(ctx, (val>>7)&1);
}

void BJX2_MemEthPhy_VmRxByte(
	BJX2_Context *ctx, int val)
{
	u64 tv;
	int pos, ix;

	BJX2_MemEthPhy_VmCrcUpdateByte(ctx, val);

	pos=bjx2_eth_rxpos_e;
	bjx2_eth_rxpos_e=(pos+1)&4095;
	
	ix=(pos>>3)&511;
	tv=bjx2_eth_rxbuf[ix];
	tv&=~(255ULL<<((pos&7)*8));
	tv|=(val&255ULL)<<((pos&7)*8);
	bjx2_eth_rxbuf[ix]=tv;
}

void BJX2_MemEthPhy_VmRxFrame(
	BJX2_Context *ctx,
	u64 mac_dst, u64 mac_src,
	int tag,
	byte *buf, int sz)
{
	int i, crc;

	bjx2_eth_runcrc=0xFFFFFFFF;

	BJX2_MemEthPhy_VmRxByte(ctx, (mac_dst>>40)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_dst>>32)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_dst>>24)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_dst>>16)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_dst>> 8)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_dst>> 0)&255);

	BJX2_MemEthPhy_VmRxByte(ctx, (mac_src>>40)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_src>>32)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_src>>24)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_src>>16)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_src>> 8)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (mac_src>> 0)&255);

	BJX2_MemEthPhy_VmRxByte(ctx, (tag>> 8)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (tag>> 0)&255);
	
	for(i=0; i<sz; i++)
	{
		BJX2_MemEthPhy_VmRxByte(ctx, buf[i]);
	}

	for(; i<46; i++)
	{
		BJX2_MemEthPhy_VmRxByte(ctx, 0);
	}

	crc=~bjx2_eth_runcrc;

	BJX2_MemEthPhy_VmRxByte(ctx, (crc>>24)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (crc>>16)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (crc>> 8)&255);
	BJX2_MemEthPhy_VmRxByte(ctx, (crc>> 0)&255);
}

void BJX2_MemEthPhy_VmRxFrame_IPv4(
	BJX2_Context *ctx,
	u32 ip_dst, u64 ip_src,
	int proto,
	byte *buf, int sz)
{
	byte tbuf[768];
	
	tbuf[0]=0x54;
	tbuf[1]=0x00;
	bjx2_setu16be(tbuf+2, 20+sz);
	bjx2_setu16be(tbuf+4, 1);
	bjx2_setu16be(tbuf+6, 0);
	tbuf[8]=255;
	tbuf[9]=proto;
	bjx2_setu16be(tbuf+10, 0);
	bjx2_setu32be(tbuf+12, ip_src);
	bjx2_setu32be(tbuf+16, ip_dst);
	memcpy(tbuf+20, buf, sz);
	BJX2_MemEthPhy_VmRxFrame(ctx,
		0xFFFFFFFFFFFFULL, bjx2_eth_dummymac,
		0x0800, tbuf, sz+0x20);
}


u16 BJX2_MemEthPhy_TcpCrc(byte *buf, int sz)
{
	int csum;
	int i, j, n;
	
	csum=0;
	n=sz/2;
	for(i=0; i<n; i++)
	{
		j=(buf[i*2+0]<<8)+buf[i*2+1];
		csum+=j;
	}
	if(sz&1)
	{
		j=(buf[n*2+0]<<8);
		csum+=j;
	}
	while(csum>>16)
		{ csum=(csum&0xFFFF)+(csum>>16); }
	return(csum^0xFFFF);
}

void BJX2_MemEthPhy_VmRxFrame_UDPv4(
	BJX2_Context *ctx,
	u32 ip_dst, u64 ip_src,
	u16 port_dst, u16 port_src,
	byte *buf, int sz)
{
	byte tbuf[768];
	int crc;

	bjx2_setu32be(tbuf+0, ip_src);
	bjx2_setu32be(tbuf+4, ip_dst);
	tbuf[8]=0;
	tbuf[9]=17;
	bjx2_setu16be(tbuf+10, 8+sz);

	bjx2_setu16be(tbuf+12+0, port_src);
	bjx2_setu16be(tbuf+12+2, port_dst);
	bjx2_setu16be(tbuf+12+4, sz+8);
	bjx2_setu16be(tbuf+12+6, 0);
	memcpy(tbuf+12+8, buf, sz);

	crc=BJX2_MemEthPhy_TcpCrc(tbuf, sz+12+8);
	bjx2_setu16be(tbuf+12+6, crc);

	BJX2_MemEthPhy_VmRxFrame_IPv4(ctx,
		ip_dst, ip_src, 17, tbuf+12, sz+8);
}

void BJX2_MemEthPhy_VmRxFrame_TCPv4(
	BJX2_Context *ctx,
	u32 ip_dst, u64 ip_src,
	u16 port_dst, u16 port_src,
	byte *buf, int sz)
{
	static u32 rov;
	int crc;

	byte tbuf[768];

	bjx2_setu32be(tbuf+0, ip_src);
	bjx2_setu32be(tbuf+4, ip_dst);
	tbuf[8]=0;
	tbuf[9]=6;
	bjx2_setu16be(tbuf+10, 20+sz);

	bjx2_setu16be(tbuf+12+0, port_src);
	bjx2_setu16be(tbuf+12+2, port_dst);

	bjx2_setu32be(tbuf+12+4, rov++);
	bjx2_setu32be(tbuf+12+8, 0);

	tbuf[12+12]=0x05;
	tbuf[12+13]=0x00;
	bjx2_setu16be(tbuf+12+14, 0xFFFF);
	bjx2_setu16be(tbuf+12+16, 0);
	bjx2_setu16be(tbuf+12+18, 0);

	memcpy(tbuf+12+20, buf, sz);

	crc=BJX2_MemEthPhy_TcpCrc(tbuf, sz+12+20);
	bjx2_setu16be(tbuf+12+16, crc);

	BJX2_MemEthPhy_VmRxFrame_IPv4(ctx,
		ip_dst, ip_src, 6, tbuf+12, sz+20);
}

void BJX2_MemEthPhy_VmTxFrame_ARP(
	BJX2_Context *ctx,
	u64 mac_dst, u64 mac_src,
	byte *buf, int sz)
{
	byte tbuf[64];

	u64 smac, tmac;
	u32 sip, tip;
	int htype, ptype;
	int hlen, plen, opr;
	
	htype=bjx2_getu16be(buf+0);
	ptype=bjx2_getu16be(buf+2);
	hlen=buf[4];
	plen=buf[5];
	opr=bjx2_getu16be(buf+6);
	
	if(htype!=0x0001)
		return;
	if(ptype!=0x0800)
		return;
	if(hlen!=6)
		return;
	if(plen!=4)
		return;
	smac=bjx2_getu48be(buf+8);
	sip=bjx2_getu32be(buf+14);
	tmac=bjx2_getu48be(buf+18);
	tip=bjx2_getu32be(buf+24);
	
	if(opr!=1)
		return;
	
	bjx2_setu16be(tbuf+0, 0x0001);
	bjx2_setu16be(tbuf+2, 0x0800);
	tbuf[4]=6;
	tbuf[5]=4;
	bjx2_setu16be(tbuf+6, 0x0002);

	bjx2_setu48be(buf+8, bjx2_eth_dummymac);
	bjx2_setu32be(buf+14, tip);
	bjx2_setu48be(buf+18, smac);
	bjx2_setu32be(buf+24, sip);
	
	BJX2_MemEthPhy_VmRxFrame(ctx,
		mac_src, bjx2_eth_dummymac, 0x0806,
		tbuf, 28);
}

void BJX2_VNetPump_UDPv4(
	BJX2_Context *ctx,
	u32 ip_src, u32 ip_dst,
	int port_src, int port_dst,
	byte *buf, int sz)
{
	BJX2_IpNetSocket *sock;
	BJX2_IpNetPacket *pck, *pcur;

	sock=BJX2_VNetLookupSocket_UDPv4(ctx, ip_dst, 0, port_dst, 0);
	if(sock)
	{
		pck=BJX2_VNetAllocPacket(ctx, sz);
		
		pck->addr_src_lo=ip_src;
		pck->addr_src_hi=0;
		pck->addr_dst_lo=ip_dst;
		pck->addr_dst_hi=0;
		pck->port_src=port_src;
		pck->port_dst=port_dst;
		memcpy(pck->data, buf, sz);
		
		pcur=sock->msgqueue;
		if(pcur)
		{
			while(pcur->next)
				pcur=pcur->next;
			pck->next=NULL;
			pcur->next=pck;
		}else
		{
			pck->next=sock->msgqueue;
			sock->msgqueue=pck;
		}
		if(sock->Poke)
			sock->Poke(ctx, sock);
		return;
	}
	
	if( ((ip_dst&bjx2_eth_dummy_hostmsk) ==
			(bjx2_eth_dummy_hostv4&bjx2_eth_dummy_hostmsk)) &&
		(ip_dst!=bjx2_eth_dummy_hostv4))
	{
		/* IP within the VLAN */
		BJX2_MemEthPhy_VmRxFrame_UDPv4(ctx,
			ip_dst, ip_src,
			port_dst, port_src,
			buf, sz);
		return;
	}
	
	if((ip_dst&0xFFFF0000)==0xA9FE0000)
	{
		/* Link-Local */
		BJX2_MemEthPhy_VmRxFrame_UDPv4(ctx,
			ip_dst, ip_src,
			port_dst, port_src,
			buf, sz);
		return;
	}
}

void BJX2_VNetPump_TCPv4(
	BJX2_Context *ctx,
	u32 ip_src, u32 ip_dst,
	int port_src, int port_dst,
	byte *buf, int sz)
{
	BJX2_IpNetSocket *sock;
	BJX2_IpNetPacket *pck, *pcur;
	int islocal;

	islocal=0;

	if( ((ip_dst&bjx2_eth_dummy_hostmsk) ==
			(bjx2_eth_dummy_hostv4&bjx2_eth_dummy_hostmsk)) &&
		(ip_dst!=bjx2_eth_dummy_hostv4))
			{ islocal=1; }

	if((ip_dst&0xFFFF0000)==0xA9FE0000)
		{ islocal=1; }

	/* check for connected */
	sock=BJX2_VNetLookupSocket_TCPv4(ctx, ip_dst, ip_src, port_dst, port_src);
	if(!sock)
	{
		/* check for listening */
		sock=BJX2_VNetLookupSocket_TCPv4(ctx,
			ip_dst, 0, port_dst, 0);
	}
	if(!sock && !islocal)
	{
		/* check for outside world */
		sock=BJX2_VNetLookupSocket_TCPv4(ctx,
			0, 0, 0, 0);
	}
	if(sock)
	{
		pck=BJX2_VNetAllocPacket(ctx, sz);
		pck->addr_src_lo=ip_src;
		pck->addr_src_hi=0;
		pck->addr_dst_lo=ip_dst;
		pck->addr_dst_hi=0;
		pck->port_src=port_src;
		pck->port_dst=port_dst;
		memcpy(pck->data, buf, sz);
		
		pcur=sock->msgqueue;
		if(pcur)
		{
			while(pcur->next)
				pcur=pcur->next;
			pck->next=NULL;
			pcur->next=pck;
		}else
		{
			pck->next=sock->msgqueue;
			sock->msgqueue=pck;
		}
		if(sock->Poke)
			sock->Poke(ctx, sock);
		return;
	}
	
	if( ((ip_dst&bjx2_eth_dummy_hostmsk) ==
			(bjx2_eth_dummy_hostv4&bjx2_eth_dummy_hostmsk)) &&
		(ip_dst!=bjx2_eth_dummy_hostv4))
	{
		/* IP within the VLAN */
		BJX2_MemEthPhy_VmRxFrame_TCPv4(ctx,
			ip_dst, ip_src,
			port_dst, port_src,
			buf, sz);
		return;
	}
	
	if((ip_dst&0xFFFF0000)==0xA9FE0000)
	{
		/* Link-Local */
		BJX2_MemEthPhy_VmRxFrame_TCPv4(ctx,
			ip_dst, ip_src,
			port_dst, port_src,
			buf, sz);
		return;
	}
}

void BJX2_MemEthPhy_VmTxFrame_UDPv4(
	BJX2_Context *ctx,
	u32 ip_src, u32 ip_dst,
	byte *buf, int sz)
{
	int port_src, port_dst, len, crc;

	port_src=bjx2_getu16be(buf+0);
	port_dst=bjx2_getu16be(buf+2);
	len=bjx2_getu16be(buf+4);
	crc=bjx2_getu16be(buf+6);
	
	BJX2_VNetPump_UDPv4(ctx,
		ip_src, ip_dst,
		port_src, port_dst,
		buf+8, len-8);
}

void BJX2_MemEthPhy_VmTxFrame_TCPv4(
	BJX2_Context *ctx,
	u32 ip_src, u32 ip_dst,
	byte *buf, int sz)
{
	int port_src, port_dst, len, crc;

	port_src=bjx2_getu16be(buf+0);
	port_dst=bjx2_getu16be(buf+2);
	len=bjx2_getu16be(buf+4);
	crc=bjx2_getu16be(buf+16);
	
	BJX2_VNetPump_TCPv4(ctx,
		ip_src, ip_dst,
		port_src, port_dst,
		buf+20, sz-20);
}

void BJX2_MemEthPhy_VmTxFrame_IPv4(
	BJX2_Context *ctx,
	u64 mac_dst, u64 mac_src,
	byte *buf, int sz)
{
	u32 sip, tip;
	int ihl;
	int ttl, proto, hcrc, totlen;

	ihl=((buf[0]>>4)&15)*4;
	totlen=bjx2_getu16be(buf+2);
	ttl=buf[8];
	proto=buf[9];
	hcrc=bjx2_getu16be(buf+10);
	sip=bjx2_getu32be(buf+12);
	tip=bjx2_getu32be(buf+16);
	
	if(proto==1)
	{
		/* ICMP */
//		BJX2_MemEthPhy_VmTxFrame_UDPv4(ctx, sip, tip,
//			buf+ihl, totlen-ihl);
		return;
	}

	if(proto==17)
	{
		/* UDP */
		BJX2_MemEthPhy_VmTxFrame_UDPv4(ctx, sip, tip,
			buf+ihl, totlen-ihl);
		return;
	}

	if(proto==6)
	{
		/* TCP */
		BJX2_MemEthPhy_VmTxFrame_TCPv4(ctx, sip, tip,
			buf+ihl, totlen-ihl);
		return;
	}
}

void BJX2_MemEthPhy_VmTxFrame_IPv6(
	BJX2_Context *ctx,
	u64 mac_dst, u64 mac_src,
	byte *buf, int sz)
{
}

void BJX2_MemEthPhy_VmTxFrame(
	BJX2_Context *ctx,
	u64 mac_dst, u64 mac_src,
	int tag,
	byte *buf, int sz)
{
	if(tag==0x0806)
	{
		/* ARP */
		BJX2_MemEthPhy_VmTxFrame_ARP(ctx,
			mac_dst, mac_src, buf, sz);
	}

	if(tag==0x0800)
	{
		/* IPv4 */
		BJX2_MemEthPhy_VmTxFrame_IPv4(ctx,
			mac_dst, mac_src, buf, sz);
	}

	if(tag==0x86DD)
	{
		/* IPv6 */
		BJX2_MemEthPhy_VmTxFrame_IPv6(ctx,
			mac_dst, mac_src, buf, sz);
	}
}

int BJX2_MemEthPhy_VmGetTxByte(BJX2_Context *ctx)
{
	u64 tv;
	int pos, ix, v;

	pos=bjx2_eth_txpos_s;
	bjx2_eth_txpos_s=(pos+1)&4095;
	
	ix=(pos>>3)&511;
	tv=bjx2_eth_txbuf[ix];
	v=(tv>>((pos&7)*8))&255;
	return(v);
}

u64 BJX2_MemEthPhy_VmGetTxWord2(
	BJX2_Context *ctx)
{
	int v0, v1, v;
	v0=BJX2_MemEthPhy_VmGetTxByte(ctx);
	v1=BJX2_MemEthPhy_VmGetTxByte(ctx);
	v=(v0<<8)|v1;
	return(v);
}

u64 BJX2_MemEthPhy_VmGetTxWord4(
	BJX2_Context *ctx)
{
	u32 v0, v1, v2, v3, v;
	v0=BJX2_MemEthPhy_VmGetTxByte(ctx);
	v1=BJX2_MemEthPhy_VmGetTxByte(ctx);
	v2=BJX2_MemEthPhy_VmGetTxByte(ctx);
	v3=BJX2_MemEthPhy_VmGetTxByte(ctx);
	v=(v0<<24)|(v1<<16)|(v2<<8)|v3;
	return(v);
}

u64 BJX2_MemEthPhy_VmGetTxWord6(
	BJX2_Context *ctx)
{
	u64 tv;
	int i;
	
	tv=0;
	for(i=0; i<6; i++)
		tv=(tv<<8)|BJX2_MemEthPhy_VmGetTxByte(ctx);
	return(tv);
}

s64 BJX2_MemEthPhy_GetQWord(BJX2_Context *ctx,
	BJX2_MemSpan *sp, bjx2_addr addr)
{
	int ra;

//	BJX2_MemEdgeWalk_ProbeUpdate(ctx);

	ra=addr-sp->addr_base;
	ra=((ra>>3)&2047);

	if((ra>=0) && (ra<=511))
		{ return(bjx2_eth_rxbuf[ra&511]); }
	if((ra>=512) && (ra<=1023))
		{ return(bjx2_eth_txbuf[ra&511]); }

	if(ra==0x700)
		{ return(bjx2_eth_rxpos_s); }
	if(ra==0x701)
		{ return(bjx2_eth_rxpos_e); }
	if(ra==0x702)
		{ return(bjx2_eth_txpos_s); }
	if(ra==0x703)
		{ return(bjx2_eth_txpos_e); }

	if(ra==0x704)
		{ return(bjx2_eth_rxpos_s|(bjx2_eth_rxpos_e<<16)); }
	if(ra==0x705)
		{ return(bjx2_eth_txpos_s|(bjx2_eth_txpos_e<<16)); }

	return(0);
}

int BJX2_MemEthPhy_SetQWord(BJX2_Context *ctx,
	BJX2_MemSpan *sp, bjx2_addr addr, s64 val)
{
	static byte tmbuf[2048];
	u64 mac_d, mac_s;
	int ra, tg, i, l;

//	BJX2_MemEdgeWalk_ProbeUpdate(ctx);

	ra=addr-sp->addr_base;
	ra=((ra>>3)&2047);

	if((ra>=0) && (ra<=511))
		{ bjx2_eth_rxbuf[ra&511]=val; }
	if((ra>=512) && (ra<=1023))
		{ bjx2_eth_txbuf[ra&511]=val; }

	if(ra==0x700)
		{ bjx2_eth_rxpos_s=val; }
	if(ra==0x701)
		{ bjx2_eth_rxpos_e=val; }
	if(ra==0x702)
		{ bjx2_eth_txpos_s=val; }
	if(ra==0x703)
		{ bjx2_eth_txpos_e=val; }

	if(ra==0x704)
	{
		bjx2_eth_rxpos_s=(val>> 0)&0xFFFF;
		bjx2_eth_rxpos_e=(val>>16)&0xFFFF;
	}
	if(ra==0x705)
	{
		bjx2_eth_txpos_s=(val>> 0)&0xFFFF;
		bjx2_eth_txpos_e=(val>>16)&0xFFFF;
	}

	if(bjx2_eth_txpos_e!=bjx2_eth_txpos_s)
	{
		mac_d=BJX2_MemEthPhy_VmGetTxWord6(ctx);
		mac_s=BJX2_MemEthPhy_VmGetTxWord6(ctx);
		tg=BJX2_MemEthPhy_VmGetTxWord2(ctx);
		
		l=(bjx2_eth_txpos_e-bjx2_eth_txpos_s)&4095;
		for(i=0; i<l; i++)
		{
			tmbuf[i]=BJX2_MemEthPhy_VmGetTxByte(ctx);
		}
		BJX2_MemEthPhy_VmGetTxWord4(ctx);
		bjx2_eth_txpos_s=bjx2_eth_txpos_e;

		BJX2_MemEthPhy_VmTxFrame(ctx, mac_d, mac_s, tg, tmbuf, l);
	}

	return(0);
}

int BJX2_MemDefineEthPhy(BJX2_Context *ctx,
	char *name, bjx2_addr base, bjx2_addr lim)
{
	BJX2_MemSpan *sp;
	
	sp=BJX2_MemAllocSpan(ctx);
	
	sp->name=name;
	sp->addr_base=base;
	sp->addr_lim=lim;
	sp->addr_sz=lim-base;
	
	sp->GetByte=BJX2_MemRamCb_GetFault;
	sp->GetWord=BJX2_MemRamCb_GetFault;
	sp->GetDWord=BJX2_MemRamCb_GetFault;
	sp->GetQWord=BJX2_MemEthPhy_GetQWord;
	sp->GetXWord=BJX2_MemRamCb_GetFaultXW;
	
	sp->SetByte=BJX2_MemRamCb_SetFault;
	sp->SetWord=BJX2_MemRamCb_SetFault;
	sp->SetDWord=BJX2_MemRamCb_SetFault;
	sp->SetQWord=BJX2_MemEthPhy_SetQWord;
	sp->SetXWord=BJX2_MemRamCb_SetFaultXW;

	BJX2_MemAddSpan(ctx, sp);
	return(0);
}

