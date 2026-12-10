/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

ENTRY(reset_handler)

MEMORY 
{
    FLASH       (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
    ITCM        (xrw) : ORIGIN = 0x00000000, LENGTH = 128K
    DTCM        (xrw) : ORIGIN = 0x20000000, LENGTH = 128K
    AXISRAM     (xrw) : ORIGIN = 0x24010000, LENGTH = 328K
    SRAM1       (xrw) : ORIGIN = 0x30000000, LENGTH = 16K
    SRAM2       (xrw) : ORIGIN = 0x30004000, LENGTH = 16K
    BKPSRAM     (xrw) : ORIGIN = 0x38800000, LENGTH = 4K
}

SECTIONS
{
    .vectors : {
        . = ALIGN(4);
        KEEP(*(.vectors))
        . = ALIGN(4);
    } >FLASH

    .text : {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        . = ALIGN(4);
        _etext = .;
    } >FLASH

    .rodata : {
        . = ALIGN(4);
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
    } >FLASH

    .itcm_code : {
        . = ALIGN(4);
        _sitcm = .;
        *(.itcm_code)
        *(.itcm_code*)
        . = ALIGN(4);
        _eitcm = .;
    } >ITCM AT> FLASH
    _siitcm = LOADADDR(.itcm_code);
    
    .dtcm_data : {
        . = ALIGN(4);
        _sdtcm = .;
        *(.dtcm_data)
        *(.dtcm_data*)
        . = ALIGN(4);
        _edtcm = .;
    } >DTCM AT> FLASH
    _sidtcm = LOADADDR(.dtcm_data);
    
    .data : {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } >AXISRAM AT> FLASH
	_sidata = LOADADDR(.data);
	
    .bss (NOLOAD): {
    	. = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } >AXISRAM

    PROVIDE(end = .);
    PROVIDE(_end = .);

    .stack (NOLOAD): {
        . = ALIGN(8);
        _sstack = .;
        . = . + 4K;
        . = ALIGN(8);
        _estack = .;
    } >DTCM
}
