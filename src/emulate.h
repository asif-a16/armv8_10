#define NEG 0x8
#define ZRO 0x4
#define CAR 0x2
#define OVF 0x1
//pstate = NZCV

typedef struct state {
	long reg[31];
	long ZERO = 0;
	long PC = 0;
	char pstate = ZRO;
} state_t;
