/* RA4M1 boot ROM reads these fixed addresses on reset. */
. = 0x400;
LONG(0xFFFFFFFF)  /* OFS0: watchdogs start under software control. */
LONG(0xFFFFCECF)  /* OFS1: start the 48 MHz HOCO at reset. */
. = 0x43C;        /* Leave the security MPU settings erased. */
