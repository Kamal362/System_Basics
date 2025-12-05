//MODELING OUR COMPUTER DATABASE DATATYPES/FEILDS
typedef struct CComp CComp; 

// CComp means Classic Computer

enum {
	NAMELEN = 16, // byte
	MAKELEN = 16,
	CPULEN  = 8,
	MEMLEN  = 8,
	DESCLEN = 256 - NAMELEN - MAKELEN - CPULEN - MEMLEN - 2 * sizeof(int),

};


struct CComp{
	int  id;
	char name[NAMELEN];
	char make[MAKELEN];
	char cpu[CPULEN];
	char memory[MEMLEN];
	int  year;
	char desc[DESCLEN];
};
