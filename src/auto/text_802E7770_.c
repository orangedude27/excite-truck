/* Empty SDK hooks and a trivial callback invoker that had no original source
 * file. The SPU code calls fn_802E7770 / callCallbackIfSet through the local aliases
 * spuIdleNoop / invokeCallback. */

/* No-op SPU idle hook (spuIdleNoop): called once just before spuRegisterResetCallback
 * registers the SPU reset callback; this build leaves it empty. */
void fn_802E7770(void) {}

/* Invokes callback if it is non-null, then returns 0; spu.c calls this
 * invokeCallback. */
/* Invoke callback if it is non-null; always returns 0. Used by spu.c's reset handling (invokeCallback). */ int callCallbackIfSet(int (*callback)(void)) {
    if (callback != 0) {
        callback();
    }
    return 0;
}

/* No-op subsystem startup hook, paired with the shutdown hook kernelShutdownTeardownNoop.
 * Called just after LCEnable during kernel boot; intentionally empty here. */
void fn_802E77A8(void) {}

/* Final no-op teardown hook in the kernel shutdown sequence (KERNEL_Shutdown);
 * this build leaves it empty. */
/* Final no-op teardown hook in the kernel shutdown sequence (KERNEL_Shutdown); empty in this build. */ void kernelShutdownTeardownNoop(void) {}

