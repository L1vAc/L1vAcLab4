/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b=0,s=0,e=1,policy=POLICY_LRU,write_allocate=0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while(b<31&&cache_load(1u<<b))
    {
    	b++;
	}
    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    int step=((uint32_t)512)<<b;
    for(int i=1;i<=17;i++) 
	{
        cache_flush();
        for(int j=0;j<i;j++) 
		{
			(void)cache_load((uint32_t)j*step);
		}
        int hits=0;
        for(int j=0;j<i;j++) 
		{
			hits+=cache_load((uint32_t)j*step);
		}
        if(hits==i)
        {
        	e=i;
		}
        else
		{
			break;
		}
    }
    if(e<1)
	{
		e=1;
	}
    uint32_t lo=(uint32_t)e,hi=((uint32_t)512)*(uint32_t)e;
    while(lo<hi) 
	{
        uint32_t mid=(lo+hi+1)/2;
        cache_flush();
        for(int i=0;i<(int)mid;i++) 
		{
			(void)cache_load((uint32_t)i<<b);
		}
        int hits=0;
        for(int i=0;i<(int)mid;i++)
		{
			hits+=cache_load((uint32_t)i<<b);
		}
        if(hits==(int)mid)
		{
			lo=mid;
		}
        else
		{
			hi=mid-1;
		}
	}
    for(s=0;s<=9;s++)
    {
    	if((((uint32_t)1)<<s)*(uint32_t)e==lo)
    	{
    		break;
		}
	}
    if(s>9)
	{
		s=9;
	}
    if (e>1)
	{
        int cnt=0;
        for(int t=0;t<100;t++) 
		{
            cache_flush();
            for(int i=0;i<e;i++)
			{
				(void)cache_load((uint32_t)i*step);
			}
            (void)cache_load(0);                        
            (void)cache_load((uint32_t)e*step);      
            if(cache_load(0))
			{
				cnt++;
			}                 
        }
        if(cnt==0)
		{
			policy=POLICY_FIFO;
		}
        else if(cnt==100)
		{
			policy=POLICY_LRU;
		}
        else
		{
			policy=POLICY_RANDOM;
		}
    }
	cache_flush();
	cache_store(0x1000);             
	write_allocate=cache_load(0x1000); 
    report(b,s,e,policy,write_allocate);
}
