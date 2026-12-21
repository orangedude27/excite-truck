// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *gAXDmaBuffer;
extern unsigned char sAXDmaBufferData[];
extern void *memcpy(void *, const void *, unsigned long);
/* Point the AX DSP DMA work-buffer global at its static 0x4000-byte backing store. */
void initAXDmaBuffer(void) {
    gAXDmaBuffer = sAXDmaBufferData;
}

/* Empty AX DSP shutdown hook called from KERNEL_Shutdown; intentionally does nothing. */ void axDspShutdownStub(void) {

}

extern void *sAXDspInitDone;
/* Store the caller's pointer into the AX DSP init-done flag global (sAXDspInitDone). */ void setAXDspInitDone(void* flag) {
    /* Set the AX DSP initialization flag global (sAXDspInitFlag). */
    sAXDspInitDone = flag;
}

/* AX DSP init callback: clear the DSP init flag so the next init pass starts fresh. */
void __AXDSPInitCallback_801293D0(void) {
    sAXDspInitDone = 0;
}

/* Copy the AX DSP DMA work buffer (0x4000 bytes) out to dst; inverse of writeAXDmaBuffer. */ void readAXDmaBuffer(void *dst) {
    /* Copy 0x4000 bytes from the AX DSP DMA buffer into dst (inverse of writeAXDmaBuffer). */
    memcpy(dst, gAXDmaBuffer, 0x4000);
}

/* Copy 0x4000 bytes from src into the AX DSP DMA buffer pointed to by gAXDmaBuffer (inverse of readAXDmaBuffer). */
/* Copy 0x4000 bytes from src into the AX DSP DMA buffer (inverse of readAXDmaBuffer). */ void writeAXDmaBuffer(void *src) {
    memcpy(gAXDmaBuffer, src, 0x4000);
}

