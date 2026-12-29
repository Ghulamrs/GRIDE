;******************************************************************************
;* G3 TMS320C6x C/C++ Codegen                                       PC v8.2.2 *
;* Date/Time created: Thu Dec 24 17:49:25 2026                                *
;******************************************************************************
	.compiler_opts --abi=eabi --array_alignment=8 --endian=little --hll_source=on --long_precision_bits=32 --mem_model:code=near --mem_model:const=data --mem_model:data=far_aggregates --object_format=elf --quiet --silicon_version=6740 --symdebug:none 

;******************************************************************************
;* GLOBAL FILE PARAMETERS                                                     *
;*                                                                            *
;*   Architecture      : TMS320C674x                                          *
;*   Optimization      : Enabled at level 2                                   *
;*   Optimizing for    : Speed                                                *
;*                       Based on options: -o2, no -ms                        *
;*   Endian            : Little                                               *
;*   Interrupt Thrshld : Disabled                                             *
;*   Data Access Model : Far Aggregate Data                                   *
;*   Pipelining        : Enabled                                              *
;*   Speculate Loads   : Enabled with threshold = 0                           *
;*   Memory Aliases    : Presume are aliases (pessimistic)                    *
;*   Debug Info        : No Debug Info                                        *
;*                                                                            *
;******************************************************************************

	.asg	A15, FP
	.asg	B14, DP
	.asg	B15, SP
	.global	$bss

;	C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2\bin\opt6x.exe (its two temporary files)
	.sect	".text"
	.clink
	.global	saxpyn

;******************************************************************************
;* FUNCTION NAME: saxpyn                                                      *
;*                                                                            *
;*   Regs Modified     : A0,A1,A2,A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,A19,A20,   *
;*                           A21,A22,A23,A24,A25,A26,A27,A28,A29,A30,A31,B0,  *
;*                           B1,B2,B3,B4,B5,B6,B7,B8,B9,B16,B17,B18,B19,B20,  *
;*                           B21,B22,B23,B24,B25,B26,B27,B28,B29,B30,B31      *
;*   Regs Used         : A0,A1,A2,A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,A19,A20,   *
;*                           A21,A22,A23,A24,A25,A26,A27,A28,A29,A30,A31,B0,  *
;*                           B1,B2,B3,B4,B5,B6,B7,B8,B9,DP,SP,B16,B17,B18,B19,*
;*                           B20,B21,B22,B23,B24,B25,B26,B27,B28,B29,B30,B31  *
;*   Local Frame Size  : 0 Args + 0 Auto + 4 Save = 4 byte                    *
;******************************************************************************
saxpyn:
;** --------------------------------------------------------------------------*

           CMPGT   .L1     A4,0,A0           ; [A_L674] |12| 
||         ZERO    .S1     A6                ; [A_S674] 
||         MVKL    .S2     fb,B5             ; [B_Sb674] 

   [!A0]   B       .S1     $C$L4             ; [A_S674] |12| 
|| [ A0]   MV      .L2X    A4,B8             ; [B_L674] 

   [ A0]   MVC     .S2     B8,ILC            ; [B_Sb674] 
           MVKL    .S2     fa,B4             ; [B_Sb674] 
           MVKH    .S2     fa,B4             ; [B_Sb674] 
           SET     .S1     A6,24,29,A6       ; [A_S674] 
           MVKH    .S2     fb,B5             ; [B_Sb674] 
           ; BRANCHCC OCCURS {$C$L4}         ; [] |12| 
;*----------------------------------------------------------------------------*
;*   SOFTWARE PIPELINE INFORMATION
;*
;*      Loop found in file               : spl-k.c
;*      Loop source line                 : 12
;*      Loop opening brace source line   : 12
;*      Loop closing brace source line   : 12
;*      Known Minimum Trip Count         : 1                    
;*      Known Maximum Trip Count         : 1024                    
;*      Known Max Trip Count Factor      : 1
;*      Loop Carried Dependency Bound(^) : 0
;*      Unpartitioned Resource Bound     : 2
;*      Partitioned Resource Bound(*)    : 2
;*      Resource Partition:
;*                                A-side   B-side
;*      .L units                     0        0     
;*      .S units                     0        0     
;*      .D units                     1        2*    
;*      .M units                     1        0     
;*      .X cross paths               0        1     
;*      .T address paths             1        2     
;*      Logical  ops (.LS)           0        1     (.L or .S unit)
;*      Addition ops (.LSD)          0        0     (.L or .S or .D unit)
;*      Bound(.L .S .LS)             0        1     
;*      Bound(.L .S .D .LS .LSD)     1        1     
;*
;*      Searching for software pipeline schedule at ...
;*         ii = 2  Schedule found with 8 iterations in parallel
;*      Done
;*
;*      Loop will be splooped
;*      Collapsed epilog stages       : 0
;*      Collapsed prolog stages       : 0
;*      Minimum required memory pad   : 0 bytes
;*
;*      Minimum safe trip count       : 1
;*----------------------------------------------------------------------------*
$C$L1:    ; PIPED LOOP PROLOG

           SPLOOP          2                 ;16 ; [A_L674] (P) 
||         MV      .S1X    B5,A4             ; [A_S674] 

;** --------------------------------------------------------------------------*
$C$L2:    ; PIPED LOOP KERNEL
           LDW     .D1T1   *A4++(4),A5       ; [A_D64P] |12| (P) <0,0> 
           NOP             4                 ; [A_L674] 

           LDW     .D2T2   *B4++(4),B6       ; [B_D64P] |12| (P) <0,5> 
||         MPYSP   .M1     A6,A5,A3          ; [A_M674] |12| (P) <0,5> 

           NOP             4                 ; [A_L674] 
           ADDSP   .L2X    B6,A3,B7          ; [B_L674] |12| (P) <0,10> 
           NOP             2                 ; [A_L674] 
           NOP             1                 ; [A_L674] 

           SPKERNEL        6,0               ; [] 
||         STW     .D2T2   B7,*B5++(4)       ; [B_D64P] |12| <0,14> 

;** --------------------------------------------------------------------------*
$C$L3:    ; PIPED LOOP EPILOG
           NOP             1                 ; [A_L674] 
;** --------------------------------------------------------------------------*
$C$L4:    
           MVKL    .S1     fb+308,A3         ; [A_S674] |12| 
           MVKH    .S1     fb+308,A3         ; [A_S674] |12| 
           LDW     .D1T1   *A3(0),A3         ; [A_D64P] |12| 
           ZERO    .L2     B4                ; [B_L674] |12| 
           MVKH    .S2     0x447a0000,B4     ; [B_Sb674] |12| 
           CALLRET .S1     __c6xabi_fixfu    ; [A_S674] |12| 
           NOP             1                 ; [A_L674] 
           MPYSP   .M1X    B4,A3,A4          ; [A_M674] |12| 
           NOP             3                 ; [A_L674] 
$C$RL0:    ; CALL-RETURN OCCURS {__c6xabi_fixfu} 0  ; [] |12| 
	.sect	".text"
	.clink
	.global	saxpy

;******************************************************************************
;* FUNCTION NAME: saxpy                                                       *
;*                                                                            *
;*   Regs Modified     : A0,A1,A2,A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,A19,A20,   *
;*                           A21,A22,A23,A24,A25,A26,A27,A28,A29,A30,A31,B0,  *
;*                           B1,B2,B3,B4,B5,B6,B7,B8,B9,B16,B17,B18,B19,B20,  *
;*                           B21,B22,B23,B24,B25,B26,B27,B28,B29,B30,B31      *
;*   Regs Used         : A0,A1,A2,A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,A19,A20,   *
;*                           A21,A22,A23,A24,A25,A26,A27,A28,A29,A30,A31,B0,  *
;*                           B1,B2,B3,B4,B5,B6,B7,B8,B9,DP,SP,B16,B17,B18,B19,*
;*                           B20,B21,B22,B23,B24,B25,B26,B27,B28,B29,B30,B31  *
;*   Local Frame Size  : 0 Args + 0 Auto + 4 Save = 4 byte                    *
;******************************************************************************
saxpy:
;** --------------------------------------------------------------------------*
           MVK     .S2     0x200,B7          ; [B_Sb674] |9| 

           SUB     .L2     B7,2,B7           ; [B_L674] 
||         MVKL    .S1     fb,A3             ; [A_S674] 

           MVC     .S2     B7,ILC            ; [B_Sb674] 
||         MVKH    .S1     fb,A3             ; [A_S674] 

;*----------------------------------------------------------------------------*
;*   SOFTWARE PIPELINE INFORMATION
;*
;*      Loop found in file               : spl-k.c
;*      Loop source line                 : 9
;*      Loop opening brace source line   : 9
;*      Loop closing brace source line   : 9
;*      Loop Unroll Multiple             : 2x
;*      Known Minimum Trip Count         : 512                    
;*      Known Maximum Trip Count         : 512                    
;*      Known Max Trip Count Factor      : 512
;*      Loop Carried Dependency Bound(^) : 0
;*      Unpartitioned Resource Bound     : 2
;*      Partitioned Resource Bound(*)    : 2
;*      Resource Partition:
;*                                A-side   B-side
;*      .L units                     0        0     
;*      .S units                     0        0     
;*      .D units                     1        2*    
;*      .M units                     2*       0     
;*      .X cross paths               0        2     
;*      .T address paths             1        2     
;*      Logical  ops (.LS)           0        2     (.L or .S unit)
;*      Addition ops (.LSD)          0        0     (.L or .S or .D unit)
;*      Bound(.L .S .LS)             0        1     
;*      Bound(.L .S .D .LS .LSD)     1        2*    
;*
;*      Searching for software pipeline schedule at ...
;*         ii = 2  Schedule found with 8 iterations in parallel
;*      Done
;*
;*      Loop will be splooped
;*      Collapsed epilog stages       : 0
;*      Collapsed prolog stages       : 0
;*      Minimum required memory pad   : 0 bytes
;*
;*      Minimum safe trip count       : 1 (after unrolling)
;*----------------------------------------------------------------------------*
$C$L5:    ; PIPED LOOP PROLOG
           SPLOOPD         2                 ;16 ; [A_L674] (P) 
;** --------------------------------------------------------------------------*
$C$L6:    ; PIPED LOOP KERNEL

           SPMASK                            ; [] 
||^        MV      .L2X    A3,B7             ; [B_L674] Define a LI twin register
||         LDDW    .D1T1   *A3++(8),A5:A4    ; [A_D64P] |9| (P) <0,0> 

           NOP             1                 ; [A_L674] 

           SPMASK                            ; [] 
||^        MVKL    .S2     fa,B16            ; [B_Sb674] 

           SPMASK                            ; [] 
||^        ZERO    .L1     A8                ; [A_L674] 
||^        MVKH    .S2     fa,B16            ; [B_Sb674] 

           SPMASK                            ; [] 
||^        SET     .S1     A8,24,29,A8       ; [A_S674] 
||         LDDW    .D2T2   *B16++(8),B9:B8   ; [B_D64P] |9| (P) <0,4> 

           MPYSP   .M1     A8,A5,A6          ; [A_M674] |9| (P) <0,5> 
           MPYSP   .M1     A8,A4,A7          ; [A_M674] |9| (P) <0,6> 
           NOP             2                 ; [A_L674] 
           ROTL    .M2     B8,0,B6           ; [B_M674] |9| (P) <0,9> Split a long life
           ADDSP   .L2X    B9,A6,B5          ; [B_L674] |9| (P) <0,10> 
           ADDSP   .L2X    B6,A7,B4          ; [B_L674] |9| (P) <0,11> 
           NOP             2                 ; [A_L674] 
           NOP             1                 ; [A_L674] 

           SPKERNEL        0,0               ; [] 
||         STDW    .D2T2   B5:B4,*B7++(8)    ; [B_D64P] |9| <0,15> 

;** --------------------------------------------------------------------------*
$C$L7:    ; PIPED LOOP EPILOG
           MVKL    .S1     fb+308,A3         ; [A_S674] |9| 
           MVKH    .S1     fb+308,A3         ; [A_S674] |9| 
           NOP             9                 ; [A_L674] 
           NOP             2                 ; [A_L674] 
           ZERO    .L2     B4                ; [B_L674] |9| 
;** --------------------------------------------------------------------------*
           LDW     .D1T1   *A3(0),A3         ; [A_D64P] |9| 
           MVKH    .S2     0x447a0000,B4     ; [B_Sb674] |9| 
           NOP             1                 ; [A_L674] 
           CALLRET .S1     __c6xabi_fixfu    ; [A_S674] |9| 
           NOP             1                 ; [A_L674] 
           MPYSP   .M1X    B4,A3,A4          ; [A_M674] |9| 
           NOP             3                 ; [A_L674] 
$C$RL2:    ; CALL-RETURN OCCURS {__c6xabi_fixfu} 0  ; [] |9| 
	.sect	".text"
	.clink
	.global	none0

;******************************************************************************
;* FUNCTION NAME: none0                                                       *
;*                                                                            *
;*   Regs Modified     : A4                                                   *
;*   Regs Used         : A4,B3                                                *
;*   Local Frame Size  : 0 Args + 0 Auto + 0 Save = 0 byte                    *
;******************************************************************************
none0:
;** --------------------------------------------------------------------------*
           RETNOP          B3,4              ; [] |15| 
           ZERO    .L1     A4                ; [A_L674] |15| 
           ; BRANCH OCCURS {B3}              ; [] |15| 
	.sect	".text"
	.clink
	.global	none

;******************************************************************************
;* FUNCTION NAME: none                                                        *
;*                                                                            *
;*   Regs Modified     :                                                      *
;*   Regs Used         : B3                                                   *
;*   Local Frame Size  : 0 Args + 0 Auto + 0 Save = 0 byte                    *
;******************************************************************************
none:
;** --------------------------------------------------------------------------*
           RETNOP          B3,5              ; [] |14| 
           ; BRANCH OCCURS {B3}              ; [] |14| 
	.sect	".text"
	.clink
	.global	dot16n

;******************************************************************************
;* FUNCTION NAME: dot16n                                                      *
;*                                                                            *
;*   Regs Modified     : A0,A3,A4,A5,A6,A7,B4,B5,B6                           *
;*   Regs Used         : A0,A3,A4,A5,A6,A7,B3,B4,B5,B6                        *
;*   Local Frame Size  : 0 Args + 0 Auto + 0 Save = 0 byte                    *
;******************************************************************************
dot16n:
;** --------------------------------------------------------------------------*

           MVKL    .S2     sb,B5             ; [B_Sb674] 
||         ZERO    .S1     A6                ; [A_S674] |11| 
||         CMPGT   .L1     A4,0,A0           ; [A_L674] |11| 


   [!A0]   BNOP            $C$L11,1          ; [] |11| 
|| [ A0]   MV      .L2X    A4,B6             ; [B_L674] 

   [ A0]   MVC     .S2     B6,ILC            ; [B_Sb674] 
           MVKH    .S2     sb,B5             ; [B_Sb674] 
           MVKL    .S1     sa,A7             ; [A_S674] 
           MVKH    .S1     sa,A7             ; [A_S674] 
           ; BRANCHCC OCCURS {$C$L11}        ; [] |11| 
;*----------------------------------------------------------------------------*
;*   SOFTWARE PIPELINE INFORMATION
;*
;*      Loop found in file               : spl-k.c
;*      Loop source line                 : 11
;*      Loop opening brace source line   : 11
;*      Loop closing brace source line   : 11
;*      Known Minimum Trip Count         : 1                    
;*      Known Maximum Trip Count         : 1024                    
;*      Known Max Trip Count Factor      : 1
;*      Loop Carried Dependency Bound(^) : 0
;*      Unpartitioned Resource Bound     : 1
;*      Partitioned Resource Bound(*)    : 1
;*      Resource Partition:
;*                                A-side   B-side
;*      .L units                     0        0     
;*      .S units                     1*       0     
;*      .D units                     1*       1*    
;*      .M units                     1*       0     
;*      .X cross paths               1        0     
;*      .T address paths             1        1     
;*      Logical  ops (.LS)           0        0     (.L or .S unit)
;*      Addition ops (.LSD)          1        0     (.L or .S or .D unit)
;*      Bound(.L .S .LS)             1*       0     
;*      Bound(.L .S .D .LS .LSD)     1*       1*    
;*
;*      Searching for software pipeline schedule at ...
;*         ii = 1  Schedule found with 9 iterations in parallel
;*      Done
;*
;*      Loop will be splooped
;*      Collapsed epilog stages       : 0
;*      Collapsed prolog stages       : 0
;*      Minimum required memory pad   : 0 bytes
;*
;*      Minimum safe trip count       : 1
;*----------------------------------------------------------------------------*
$C$L8:    ; PIPED LOOP PROLOG
           SPLOOP          1                 ;9 ; [A_L674] (P) 
;** --------------------------------------------------------------------------*
$C$L9:    ; PIPED LOOP KERNEL

           LDH     .D2T2   *B5++(2),B4       ; [B_D64P] |11| (P) <0,0> 
||         LDH     .D1T1   *A7++(2),A5       ; [A_D64P] |11| (P) <0,0> 

           NOP             4                 ; [A_L674] 
           MPY     .M1X    A5,B4,A4          ; [A_M674] |11| (P) <0,5> 
           NOP             1                 ; [A_L674] 
           SHR     .S1     A4,4,A3           ; [A_S674] |11| (P) <0,7> 

           SPKERNEL        8,0               ; [] 
||         ADD     .L1     A3,A6,A6          ; [A_L674] |11| <0,8> 

;** --------------------------------------------------------------------------*
$C$L10:    ; PIPED LOOP EPILOG
;** --------------------------------------------------------------------------*
$C$L11:    
           RETNOP          B3,4              ; [] |11| 
           MV      .L1     A6,A4             ; [A_L674] |11| 
           ; BRANCH OCCURS {B3}              ; [] |11| 
	.sect	".text"
	.clink
	.global	dot16

;******************************************************************************
;* FUNCTION NAME: dot16                                                       *
;*                                                                            *
;*   Regs Modified     : A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,A19,A20,A21,A22,A23,*
;*                           B4,B5,B6,B7,B8,B9,B16,B17,B18,B19,B20,B21,B22,   *
;*                           B23,B24                                          *
;*   Regs Used         : A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,A19,A20,A21,A22,A23,*
;*                           B3,B4,B5,B6,B7,B8,B9,B16,B17,B18,B19,B20,B21,B22,*
;*                           B23,B24                                          *
;*   Local Frame Size  : 0 Args + 0 Auto + 0 Save = 0 byte                    *
;******************************************************************************
dot16:
;** --------------------------------------------------------------------------*
           MVKL    .S2     sa,B6             ; [B_Sb674] 
           MVK     .S2     0x80,B5           ; [B_Sb674] |8| 

           MVKH    .S2     sa,B6             ; [B_Sb674] 
||         SUB     .L2     B5,1,B5           ; [B_L674] 

           MVC     .S2     B5,ILC            ; [B_Sb674] 
||         MVKL    .S1     sb,A16            ; [A_S674] 

;*----------------------------------------------------------------------------*
;*   SOFTWARE PIPELINE INFORMATION
;*
;*      Loop found in file               : spl-k.c
;*      Loop source line                 : 8
;*      Loop opening brace source line   : 8
;*      Loop closing brace source line   : 8
;*      Loop Unroll Multiple             : 8x
;*      Known Minimum Trip Count         : 128                    
;*      Known Maximum Trip Count         : 128                    
;*      Known Max Trip Count Factor      : 128
;*      Loop Carried Dependency Bound(^) : 0
;*      Unpartitioned Resource Bound     : 4
;*      Partitioned Resource Bound(*)    : 4
;*      Resource Partition:
;*                                A-side   B-side
;*      .L units                     0        0     
;*      .S units                     4*       4*    
;*      .D units                     2        2     
;*      .M units                     2        2     
;*      .X cross paths               4        4     
;*      .T address paths             2        2     
;*      Logical  ops (.LS)           0        0     (.L or .S unit)
;*      Addition ops (.LSD)          4        4     (.L or .S or .D unit)
;*      Bound(.L .S .LS)             2        2     
;*      Bound(.L .S .D .LS .LSD)     4*       4*    
;*
;*      Searching for software pipeline schedule at ...
;*         ii = 4  Schedule found with 4 iterations in parallel
;*      Done
;*
;*      Loop will be splooped
;*      Collapsed epilog stages       : 0
;*      Collapsed prolog stages       : 0
;*      Minimum required memory pad   : 0 bytes
;*
;*      Minimum safe trip count       : 1 (after unrolling)
;*----------------------------------------------------------------------------*
$C$L12:    ; PIPED LOOP PROLOG

           SPLOOPD         4                 ;16 ; [A_L674] (P) 
||         MVKH    .S1     sb,A16            ; [A_S674] 
||         ADD     .L2     8,B6,B7           ; [B_L674] 

;** --------------------------------------------------------------------------*
$C$L13:    ; PIPED LOOP KERNEL

           SPMASK                            ; [] 
||^        ADD     .L1     8,A16,A3          ; [A_L674] 
||         LDDW    .D1T1   *A16++(16),A21:A20 ; [A_D64P] |8| (P) <0,0> 
||         LDDW    .D2T2   *B7++(16),B9:B8   ; [B_D64P] |8| (P) <0,0> 

           LDDW    .D2T2   *B6++(16),B17:B16 ; [B_D64P] |8| (P) <0,1> 
||         LDDW    .D1T1   *A3++(16),A19:A18 ; [A_D64P] |8| (P) <0,1> 

           NOP             4                 ; [A_L674] 

           MPY2    .M1X    B17,A21,A23:A22   ; [A_M674] |8| (P) <0,6> 
||         MPY2    .M2X    B8,A18,B21:B20    ; [B_M674] |8| (P) <0,6> 

           MPY2    .M2X    B16,A20,B19:B18   ; [B_M674] |8| (P) <0,7> 
||         MPY2    .M1X    B9,A19,A5:A4      ; [A_M674] |8| (P) <0,7> 


           SPMASK                            ; [] 
||^        ZERO    .L2     B22               ; [B_L674] |8| 

           SPMASK                            ; [] 
||^        ZERO    .S2     B24               ; [B_Sb674] |8| 
||^        ZERO    .L2     B5                ; [B_L674] |8| 
||^        ZERO    .L1     A9                ; [A_L674] |8| 

           SPMASK                            ; [] 
||^        ZERO    .L1     A6                ; [A_L674] |8| 
||^        ZERO    .L2     B23               ; [B_L674] |8| 
||^        ZERO    .D1     A8                ; [A_D64P] |8| 
||         SHR     .S1     A23,4,A17         ; [A_S674] |8| (P) <0,10> 
||         SHR     .S2     B21,4,B4          ; [B_Sb674] |8| (P) <0,10> 

           SPMASK                            ; [] 
||^        ZERO    .D1     A7                ; [A_D64P] |8| 
||         ADD     .L1     A17,A8,A8         ; [A_L674] |8| (P) <0,11> 
||         ADD     .L2     B4,B23,B23        ; [B_L674] |8| (P) <0,11> 
||         SHR     .S2     B19,4,B4          ; [B_Sb674] |8| (P) <0,11> 
||         SHR     .S1     A5,4,A5           ; [A_S674] |8| (P) <0,11> 


           ADD     .L2     B4,B5,B5          ; [B_L674] |8| <0,12> 
||         ADD     .L1     A5,A6,A6          ; [A_L674] |8| <0,12> 
||         SHR     .S1X    B18,4,A4          ; [A_S674] |8| <0,12> 
||         SHR     .S2X    A4,4,B4           ; [B_Sb674] |8| <0,12> 

           SHR     .S2X    A22,4,B4          ; [B_Sb674] |8| <0,13> 
||         ADD     .L1     A4,A9,A9          ; [A_L674] |8| <0,13> 
||         SHR     .S1X    B20,4,A4          ; [A_S674] |8| <0,13> 
||         ADD     .L2     B4,B22,B22        ; [B_L674] |8| <0,13> 

           SPKERNEL        2,0               ; [] NOP possibly not pulled into SPKERNEL due to potential cross path stall
||         ADD     .L2     B4,B24,B24        ; [B_L674] |8| <0,14> 
||         ADD     .L1     A4,A7,A7          ; [A_L674] |8| <0,14> 

;** --------------------------------------------------------------------------*
$C$L14:    ; PIPED LOOP EPILOG
           NOP             2                 ; [A_L674] 
           ADD     .S1X    A9,B5,A3          ; [A_S674] |8| 
;** --------------------------------------------------------------------------*
           ADD     .L1     A8,A3,A3          ; [A_L674] |8| 
           NOP             1                 ; [A_L674] 

           ADD     .L2X    B24,A3,B4         ; [B_L674] |8| 
||         RET     .S2     B3                ; [B_Sb674] |8| 

           ADD     .L2     B23,B4,B4         ; [B_L674] |8| 
           NOP             1                 ; [A_L674] 
           ADD     .L1X    A7,B4,A3          ; [A_L674] |8| 
           ADD     .L1     A6,A3,A3          ; [A_L674] |8| 
           ADD     .L1X    B22,A3,A4         ; [A_L674] |8| 
           ; BRANCH OCCURS {B3}              ; [] |8| 
	.sect	".text"
	.clink
	.global	absdiffn

;******************************************************************************
;* FUNCTION NAME: absdiffn                                                    *
;*                                                                            *
;*   Regs Modified     : A0,A3,A4,A5,A6,B4,B5,B6                              *
;*   Regs Used         : A0,A3,A4,A5,A6,B3,B4,B5,B6                           *
;*   Local Frame Size  : 0 Args + 0 Auto + 0 Save = 0 byte                    *
;******************************************************************************
absdiffn:
;** --------------------------------------------------------------------------*

           MVKL    .S2     ia,B4             ; [B_Sb674] 
||         ZERO    .S1     A5                ; [A_S674] |13| 
||         CMPGT   .L1     A4,0,A0           ; [A_L674] |13| 


   [!A0]   BNOP            $C$L18,1          ; [] |13| 
|| [ A0]   MV      .L2X    A4,B6             ; [B_L674] 

   [ A0]   MVC     .S2     B6,ILC            ; [B_Sb674] 
           MVKH    .S2     ia,B4             ; [B_Sb674] 
           MVKL    .S1     ib,A6             ; [A_S674] 
           MVKH    .S1     ib,A6             ; [A_S674] 
           ; BRANCHCC OCCURS {$C$L18}        ; [] |13| 
;*----------------------------------------------------------------------------*
;*   SOFTWARE PIPELINE INFORMATION
;*
;*      Loop found in file               : spl-k.c
;*      Loop source line                 : 13
;*      Loop opening brace source line   : 13
;*      Loop closing brace source line   : 13
;*      Known Minimum Trip Count         : 1                    
;*      Known Maximum Trip Count         : 1024                    
;*      Known Max Trip Count Factor      : 1
;*      Loop Carried Dependency Bound(^) : 1
;*      Unpartitioned Resource Bound     : 1
;*      Partitioned Resource Bound(*)    : 2
;*      Resource Partition:
;*                                A-side   B-side
;*      .L units                     2*       0     
;*      .S units                     0        0     
;*      .D units                     1        1     
;*      .M units                     0        0     
;*      .X cross paths               1        0     
;*      .T address paths             1        1     
;*      Logical  ops (.LS)           0        0     (.L or .S unit)
;*      Addition ops (.LSD)          1        0     (.L or .S or .D unit)
;*      Bound(.L .S .LS)             1        0     
;*      Bound(.L .S .D .LS .LSD)     2*       1     
;*
;*      Searching for software pipeline schedule at ...
;*         ii = 2  Schedule found with 4 iterations in parallel
;*      Done
;*
;*      Loop will be splooped
;*      Collapsed epilog stages       : 0
;*      Collapsed prolog stages       : 0
;*      Minimum required memory pad   : 0 bytes
;*
;*      Minimum safe trip count       : 1
;*----------------------------------------------------------------------------*
$C$L15:    ; PIPED LOOP PROLOG
           SPLOOP          2                 ;8 ; [A_L674] (P) 
;** --------------------------------------------------------------------------*
$C$L16:    ; PIPED LOOP KERNEL

           LDW     .D1T1   *A6++(4),A4       ; [A_D64P] |13| (P) <0,0>  ^ 
||         LDW     .D2T2   *B4++(4),B5       ; [B_D64P] |13| (P) <0,0>  ^ 

           NOP             4                 ; [A_L674] 
           SUB     .L1X    B5,A4,A3          ; [A_L674] |13| (P) <0,5>  ^ 
           ABS     .L1     A3,A3             ; [A_L674] |13| <0,6>  ^ 

           SPKERNEL        3,0               ; [] 
||         ADD     .S1     A3,A5,A5          ; [A_S674] |13| <0,7>  ^ 

;** --------------------------------------------------------------------------*
$C$L17:    ; PIPED LOOP EPILOG
;** --------------------------------------------------------------------------*
$C$L18:    
           RETNOP          B3,4              ; [] |13| 
           MV      .L1     A5,A4             ; [A_L674] |13| 
           ; BRANCH OCCURS {B3}              ; [] |13| 
	.sect	".text"
	.clink
	.global	absdiff

;******************************************************************************
;* FUNCTION NAME: absdiff                                                     *
;*                                                                            *
;*   Regs Modified     : A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,B4,B5,B6,B7,B8,B9,  *
;*                           B16                                              *
;*   Regs Used         : A3,A4,A5,A6,A7,A8,A9,A16,A17,A18,B3,B4,B5,B6,B7,B8,  *
;*                           B9,B16                                           *
;*   Local Frame Size  : 0 Args + 0 Auto + 0 Save = 0 byte                    *
;******************************************************************************
absdiff:
;** --------------------------------------------------------------------------*
           MVKL    .S2     ib,B4             ; [B_Sb674] 
           MVK     .S2     0x100,B9          ; [B_Sb674] |10| 

           MVKH    .S2     ib,B4             ; [B_Sb674] 
||         SUB     .L2     B9,2,B9           ; [B_L674] 
||         MVKL    .S1     ia,A3             ; [A_S674] 

           MVC     .S2     B9,ILC            ; [B_Sb674] 
||         MVKH    .S1     ia,A3             ; [A_S674] 

;*----------------------------------------------------------------------------*
;*   SOFTWARE PIPELINE INFORMATION
;*
;*      Loop found in file               : spl-k.c
;*      Loop source line                 : 10
;*      Loop opening brace source line   : 10
;*      Loop closing brace source line   : 10
;*      Loop Unroll Multiple             : 4x
;*      Known Minimum Trip Count         : 256                    
;*      Known Maximum Trip Count         : 256                    
;*      Known Max Trip Count Factor      : 256
;*      Loop Carried Dependency Bound(^) : 0
;*      Unpartitioned Resource Bound     : 3
;*      Partitioned Resource Bound(*)    : 3
;*      Resource Partition:
;*                                A-side   B-side
;*      .L units                     3*       2     
;*      .S units                     0        0     
;*      .D units                     3*       1     
;*      .M units                     0        0     
;*      .X cross paths               1        3     
;*      .T address paths             3        1     
;*      Logical  ops (.LS)           0        0     (.L or .S unit)
;*      Addition ops (.LSD)          3        5     (.L or .S or .D unit)
;*      Bound(.L .S .LS)             2        1     
;*      Bound(.L .S .D .LS .LSD)     3*       3*    
;*
;*      Searching for software pipeline schedule at ...
;*         ii = 3  Schedule found with 4 iterations in parallel
;*      Done
;*
;*      Loop will be splooped
;*      Collapsed epilog stages       : 0
;*      Collapsed prolog stages       : 0
;*      Minimum required memory pad   : 0 bytes
;*
;*      Minimum safe trip count       : 1 (after unrolling)
;*----------------------------------------------------------------------------*
$C$L19:    ; PIPED LOOP PROLOG

           SPLOOPD         3                 ;12 ; [A_L674] (P) 
||         MV      .S1X    B4,A7             ; [A_S674] 

;** --------------------------------------------------------------------------*
$C$L20:    ; PIPED LOOP KERNEL

           SPMASK                            ; [] 
||^        ADD     .L1X    8,B4,A18          ; [A_L674] 
||^        ADD     .L2X    8,A3,B4           ; [B_L674] 
||         LDDW    .D1T1   *A3++(16),A17:A16 ; [A_D64P] |10| (P) <0,0> 

           LDDW    .D2T2   *B4++(16),B7:B6   ; [B_D64P] |10| (P) <0,1> 
||         LDDW    .D1T1   *A18++(16),A9:A8  ; [A_D64P] |10| (P) <0,1> 

           LDDW    .D1T1   *A7++(16),A9:A8   ; [A_D64P] |10| (P) <0,2> 
           NOP             2                 ; [A_L674] 

           SPMASK                            ; [] 
||^        ZERO    .L1     A5                ; [A_L674] |10| 
||         MV      .D2X    A16,B5            ; [B_D64P] |10| (P) <0,5> Define a twin register

           SPMASK                            ; [] 
||^        ZERO    .D2     B9                ; [B_D64P] |10| 
||^        ZERO    .S1     A6                ; [A_S674] |10| 
||^        ZERO    .L2     B16               ; [B_L674] |10| 
||         SUB     .S2X    B6,A8,B6          ; [B_Sb674] |10| (P) <0,6> 
||         SUB     .L1X    B7,A9,A4          ; [A_L674] |10| (P) <0,6> 


           SUB     .S1     A17,A9,A8         ; [A_S674] |10| (P) <0,7> 
||         ABS     .L2     B6,B5             ; [B_L674] |10| (P) <0,7> 
||         ABS     .L1     A4,A4             ; [A_L674] |10| (P) <0,7> 
||         SUB     .S2X    B5,A8,B6          ; [B_Sb674] |10| (P) <0,7> 

           ABS     .L1     A8,A4             ; [A_L674] |10| (P) <0,8> 
||         ADD     .S2     B5,B16,B16        ; [B_Sb674] |10| (P) <0,8> 
||         ADD     .S1     A4,A6,A6          ; [A_S674] |10| (P) <0,8> 
||         ABS     .L2     B6,B8             ; [B_L674] |10| (P) <0,8> 

           SPKERNEL        2,0               ; [] 
||         ADD     .S1     A4,A5,A5          ; [A_S674] |10| <0,9> 
||         ADD     .L2     B8,B9,B9          ; [B_L674] |10| <0,9> 

;** --------------------------------------------------------------------------*
$C$L21:    ; PIPED LOOP EPILOG
           RET     .S2     B3                ; [B_Sb674] |10| 
           ADD     .L1X    B16,A6,A3         ; [A_L674] |10| 
           ADD     .L1     A5,A3,A3          ; [A_L674] |10| 
           ADD     .L1X    B9,A3,A4          ; [A_L674] |10| 
           NOP             2                 ; [A_L674] 
           ; BRANCH OCCURS {B3}              ; [] |10| 
;*****************************************************************************
;* UNDEFINED EXTERNAL REFERENCES                                             *
;*****************************************************************************
	.global	ia
	.global	ib
	.global	fa
	.global	fb
	.global	sa
	.global	sb
	.global	__c6xabi_fixfu

;******************************************************************************
;* BUILD ATTRIBUTES                                                           *
;******************************************************************************
	.battr "TI", Tag_File, 1, Tag_Long_Precision_Bits(2)
	.battr "TI", Tag_File, 1, Tag_Bitfield_layout(2)
	.battr "TI", Tag_File, 1, Tag_ABI_enum_size(3)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_wchar_t(1)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_array_object_alignment(0)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_array_object_align_expected(0)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_PIC(0)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_PID(0)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_DSBT(0)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_stack_align_needed(0)
	.battr "c6xabi", Tag_File, 1, Tag_ABI_stack_align_preserved(0)
	.battr "TI", Tag_File, 1, Tag_Tramps_Use_SOC(1)
