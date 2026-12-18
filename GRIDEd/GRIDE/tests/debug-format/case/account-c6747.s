	.sect	".const"
L$str$0:
	.byte	37, 45, 56, 115, 32, 37, 54, 108, 100, 46, 37, 48, 50, 108, 100, 10
	.byte	0
	.text
	.global account_open
account_open:
	.dwpsn	file "account.c",line 6,column 6,is_stmt,isa 0
	.dwtag	DW_TAG_subprogram, DW_AT_name("account_open"), DW_AT_low_pc(account_open)
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("a"), DW_AT_type("struct account *"), DW_AT_location[DW_OP_breg15 -44]
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("owner"), DW_AT_type("char *"), DW_AT_location[DW_OP_breg15 -48]
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("cents"), DW_AT_type("long"), DW_AT_location[DW_OP_breg15 -52]
	.dwendtag
	STW	A15, *B15
	MV	B15, A15
	MVKL	56, B0
	MVKH	56, B0
	SUB	B15, B0, B15
	STW	B3, *-A15(4)
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	MV	B4, A4
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	MV	A6, A4
	MVKL	52, A0
	MVKH	52, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	.dwpsn	file "account.c",line 7,column 1,is_stmt,isa 0
	.dwpsn	file "account.c",line 8,column 5,is_stmt,isa 0
	SUB	B15, 8, B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	32, A4
	MVKH	32, A4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	1, A4
	MVKH	1, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	SUB	A4, A6, A4
	MV	A4, A6
	LDW	*B15, B4
	NOP	4
	ADD	B15, 8, B15
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	MVKL	L$account_open$ret0, B3
	MVKH	L$account_open$ret0, B3
	B	strncpy
	NOP	5
L$account_open$ret0:
	ADD	B15, 8, B15
	.dwpsn	file "account.c",line 9,column 5,is_stmt,isa 0
	MVKL	0, A4
	MVKH	0, A4
	EXT	A4, 24, 24, A4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	32, A4
	MVKH	32, A4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	1, A4
	MVKH	1, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	SUB	A4, A6, A4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	1, A4
	MVKH	1, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	MPY32	A4, A6, A4
	NOP	3
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	ADD	A4, A6, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	STB	A4, *A6
	.dwpsn	file "account.c",line 10,column 5,is_stmt,isa 0
	MVKL	52, A0
	MVKH	52, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	STW	A4, *A6
	.dwpsn	file "account.c",line 11,column 1,is_stmt,isa 0
	ZERO	A4
L$return$account_open:
	LDW	*-A15(4), B3
	MV	A15, B15
	LDW	*A15, A15
	NOP	4
	B	B3
	NOP	5
	.sect	".c6xabi.exidx:.text"
	.align	4
	.ulong	$EXIDX_FUNC(account_open)
	.ulong	0x83ff0207
	.text
	.text
	.global account_deposit
account_deposit:
	.dwpsn	file "account.c",line 13,column 6,is_stmt,isa 0
	.dwtag	DW_TAG_subprogram, DW_AT_name("account_deposit"), DW_AT_low_pc(account_deposit)
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("a"), DW_AT_type("struct account *"), DW_AT_location[DW_OP_breg15 -44]
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("cents"), DW_AT_type("long"), DW_AT_location[DW_OP_breg15 -48]
	.dwendtag
	STW	A15, *B15
	MV	B15, A15
	MVKL	56, B0
	MVKH	56, B0
	SUB	B15, B0, B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	MV	B4, A4
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	.dwpsn	file "account.c",line 14,column 1,is_stmt,isa 0
	.dwpsn	file "account.c",line 15,column 5,is_stmt,isa 0
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	ADD	A4, A6, A4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	STW	A4, *A6
	.dwpsn	file "account.c",line 16,column 1,is_stmt,isa 0
	ZERO	A4
L$return$account_deposit:
	MV	A15, B15
	LDW	*A15, A15
	NOP	4
	B	B3
	NOP	5
	.sect	".c6xabi.exidx:.text"
	.align	4
	.ulong	$EXIDX_FUNC(account_deposit)
	.ulong	0x83ff0007
	.text
	.text
	.global account_withdraw
account_withdraw:
	.dwpsn	file "account.c",line 18,column 5,is_stmt,isa 0
	.dwtag	DW_TAG_subprogram, DW_AT_name("account_withdraw"), DW_AT_low_pc(account_withdraw)
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("a"), DW_AT_type("struct account *"), DW_AT_location[DW_OP_breg15 -44]
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("cents"), DW_AT_type("long"), DW_AT_location[DW_OP_breg15 -48]
	.dwendtag
	STW	A15, *B15
	MV	B15, A15
	MVKL	56, B0
	MVKH	56, B0
	SUB	B15, B0, B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	MV	B4, A4
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	.dwpsn	file "account.c",line 19,column 1,is_stmt,isa 0
	.dwpsn	file "account.c",line 20,column 5,is_stmt,isa 0
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	LDW	*A4, A4
	NOP	4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	CMPGT	A4, A6, A4
	CMPEQ	0, A4, A4
	XOR	1, A4, A4
	MV	A4, A1
	[!A1]	B	L$account_withdraw$end0
	NOP	5
	.dwpsn	file "account.c",line 20,column 29,is_stmt,isa 0
	MVKL	0, A4
	MVKH	0, A4
	B	L$return$account_withdraw
	NOP	5
L$account_withdraw$end0:
	.dwpsn	file "account.c",line 21,column 5,is_stmt,isa 0
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	48, A0
	MVKH	48, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	SUB	A4, A6, A4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	STW	A4, *A6
	.dwpsn	file "account.c",line 22,column 5,is_stmt,isa 0
	MVKL	1, A4
	MVKH	1, A4
	B	L$return$account_withdraw
	NOP	5
	.dwpsn	file "account.c",line 23,column 1,is_stmt,isa 0
	ZERO	A4
L$return$account_withdraw:
	MV	A15, B15
	LDW	*A15, A15
	NOP	4
	B	B3
	NOP	5
	.sect	".c6xabi.exidx:.text"
	.align	4
	.ulong	$EXIDX_FUNC(account_withdraw)
	.ulong	0x83ff0007
	.text
	.text
	.global account_print
account_print:
	.dwpsn	file "account.c",line 25,column 6,is_stmt,isa 0
	.dwtag	DW_TAG_subprogram, DW_AT_name("account_print"), DW_AT_low_pc(account_print)
	.dwtag	DW_TAG_formal_parameter, DW_AT_name("a"), DW_AT_type("struct account *"), DW_AT_location[DW_OP_breg15 -44]
	.dwendtag
	STW	A15, *B15
	MV	B15, A15
	MVKL	56, B0
	MVKH	56, B0
	SUB	B15, B0, B15
	STW	B3, *-A15(4)
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A0
	STW	A4, *A0
	.dwpsn	file "account.c",line 26,column 1,is_stmt,isa 0
	.dwpsn	file "account.c",line 27,column 5,is_stmt,isa 0
	SUB	B15, 24, B15
	MVKL	L$str$0, A4
	MVKH	L$str$0, A4
	ADD	B15, 4, B0
	STW	A4, *B0
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	ADD	B15, 8, B0
	STW	A4, *B0
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	100, A4
	MVKH	100, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	SUB	B15, 8, B15
	MV	A6, B4
	MVKL	L$account_print$ret0, B3
	MVKH	L$account_print$ret0, B3
	B	__c6xabi_divi
	NOP	5
L$account_print$ret0:
	ADD	B15, 8, B15
	ADD	B15, 12, B0
	STW	A4, *B0
	MVKL	44, A0
	MVKH	44, A0
	SUB	A15, A0, A4
	LDW	*A4, A4
	NOP	4
	MVKL	32, A0
	MVKH	32, A0
	ADD	A4, A0, A4
	LDW	*A4, A4
	NOP	4
	SUB	B15, 8, B15
	STW	A4, *B15
	MVKL	100, A4
	MVKH	100, A4
	MV	A4, A6
	LDW	*B15, A4
	NOP	4
	ADD	B15, 8, B15
	SUB	B15, 8, B15
	MV	A6, B4
	MVKL	L$account_print$ret1, B3
	MVKH	L$account_print$ret1, B3
	B	__c6xabi_remi
	NOP	5
L$account_print$ret1:
	ADD	B15, 8, B15
	ADD	B15, 16, B0
	STW	A4, *B0
	MVKL	L$account_print$ret2, B3
	MVKH	L$account_print$ret2, B3
	B	printf
	NOP	5
L$account_print$ret2:
	ADD	B15, 24, B15
	.dwpsn	file "account.c",line 28,column 1,is_stmt,isa 0
	ZERO	A4
L$return$account_print:
	LDW	*-A15(4), B3
	MV	A15, B15
	LDW	*A15, A15
	NOP	4
	B	B3
	NOP	5
	.sect	".c6xabi.exidx:.text"
	.align	4
	.ulong	$EXIDX_FUNC(account_print)
	.ulong	0x83ff0207
	.text
	.dwtag	DW_TAG_pointer_type, DW_AT_name("struct account *"), DW_AT_type("struct account"), DW_AT_byte_size(4)
	.dwendtag
	.dwtag	DW_TAG_structure_type, DW_AT_name("struct account"), DW_AT_byte_size(36)
	.dwtag	DW_TAG_member, DW_AT_name("owner"), DW_AT_type("char [32]"), DW_AT_data_member_location(0)
	.dwtag	DW_TAG_member, DW_AT_name("balance"), DW_AT_type("long"), DW_AT_data_member_location(32)
	.dwendtag
	.dwtag	DW_TAG_array_type, DW_AT_name("char [32]"), DW_AT_type("char"), DW_AT_upper_bound(31), DW_AT_byte_size(32)
	.dwendtag
	.dwtag	DW_TAG_base_type, DW_AT_name("char"), DW_AT_byte_size(1), DW_AT_encoding(DW_ATE_signed_char)
	.dwendtag
	.dwtag	DW_TAG_base_type, DW_AT_name("long"), DW_AT_byte_size(4), DW_AT_encoding(DW_ATE_signed)
	.dwendtag
	.dwtag	DW_TAG_pointer_type, DW_AT_name("char *"), DW_AT_type("char"), DW_AT_byte_size(4)
	.dwendtag
	.global	__c6xabi_unwind_cpp_pr3
	.symdepend	"__c6xabi_unwind_cpp_pr3", ".c6xabi.exidx:.text"
	.ref	__c6xabi_divi
	.ref	__c6xabi_remi
	.ref	printf
	.ref	strncpy
