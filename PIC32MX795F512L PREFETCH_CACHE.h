//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   PREFETCH CACHE                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
WHY TO USE - Prefetch Cache module:
*	When running at high-clock rates, Wait states must be inserted into PFM (PROGRAM FLASH MEMORY) read transactions to meet the access time of the PFM. 
	Because the PFM is slower than the CPU (PFM=30Mhz, CPU=80Mhz).
	Wait states can be hidden to the core by prefetching and storing instructions in a temporary holding area that the CPU can access quickly. 
	Normally, just hold a copy of what is currently in memory to make data available to the CPU without Wait states.
*	Data path to the CPU is 32 bits wide, the data path to the PFM is 128 bits wide. 
	This wide data path provides the same bandwidth to the CPU as a 32-bit path running at four times the frequency.

Main function:
Keeps the correct + next instructions.

Cache-miss:
If the CPU requests cacheable data that is not in the cache	=>	In this case, a read is performed to the PFM at the correct address, the data is supplied to the cache and to the CPU. 
Cache-hit:
If the cache contains the data that the CPU requests		=>	In the case of a cache-hit, data is supplied to the CPU without Wait states.

ARCHITECTUTE:
16 lines (0-f), when every line include:
							TAG ARRAY				DATA ARRAY (128 bits)
							---------				----------
					LINE(x):	MASK + LTAG + LVALID + LLOCK + LTYPE    WORD3   +   WORD2   +   WORD1   +   WORD0
							(0x000)					(32 bits)   (32 bits)	(32 bits)   (32 bits)

Each line in the tag array contains the following information:
*•Mask		– address mask value
*•Tag		– tag address to match against
*•Valid bit
*•Lock bit
*•Type		– an instruction and/or data type-indicator bit

OPERATION IN POWER-SAVING MODES:
Sleep Mode:
When the device enters Sleep mode, the prefetch cache is disabled and placed into a low-power state where no clocking occurs in the Prefetch Cache module.
Idle Mode:
When the device enters Idle mode, the cache and prefetch cache clock source remains functional and the CPU stops executing code. 
Any outstanding prefetch cache completes before the Prefetch Cache module stops its clock via automatic clock gating.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_PREFECH_CACHE_INITIAL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL PREFECH CACHE***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_PREFECH_CACHE_INITIAL(void)
{
    if(PIC32MX795F512L_PREFECHchace==ENABLE_MODULE)
    {
        CHECONbits.PREFEN=0;    //Disable prefetch cache

        DELAY_1msec;
        
        CHECONbits.CHECOH=0;    //Use with prefetch cache all instruction lines in PFM (PROGRAM FLASH MEMORY) - that are not code protected

        CHECONbits.DCSZ=0;      //Disable data caching - The data caching capability is for read-only data, for example, constants

        CHECONbits.PFMWS=2;     //Two Wait states - to determine how long it must wait for a PFM access when it detects a 'Cache-miss'.
                                //On a 'Cache-hit', the cache returns data in zero Wait states.

        BMXCONbits.BMXWSDRM=0;  //Data RAM accesses from CPU have zero wait states for address setup (PFM register)
    
        CHECONbits.PREFEN=1;    //Enable prefetch cache
    }
}