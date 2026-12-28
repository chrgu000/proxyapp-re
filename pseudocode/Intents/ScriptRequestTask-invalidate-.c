uint64_t _ScriptRequestTask_invalidate(uint64_t *x0) {
    uint64_t v1 = x0[2];
    x0[2] = 0;
    objc_release(v1) ;
    uint64_t v2 = x0[3];
    x0[3] = 0;
    objc_release(v2) ;
    return objc_storeWeak(x0 + 5 /* 0x28 bytes */, 0) ; 
}
