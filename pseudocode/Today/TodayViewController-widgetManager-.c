uint64_t _TodayViewController_widgetManager(uint64_t x0) {
    uint64_t local_60, local_58, local_48;
    extern uint64_t global, global;
    code_ptr_t local_50;
    extern int32_t global;
    uint64_t v4;
    uint64_t v1 = objc_msgSend_isServersNeeded(); 
    uint64_t v2 = x0 + (uint64_t)global;
    uint64_t v3 = *(uint64_t*)v2;
    if ((v1 & 1) == 0) {
        *(uint64_t*)v2 = 0;
        objc_release(v3) ;
        v4 = 0;
        return objc_autoreleaseReturnValue(v4) ; 
    }
    if (v3 == 0) {
        uint64_t v5 = objc_opt_new(global /* ServerManager */) ;
        uint64_t v6 = *(uint64_t*)v2;
        *(uint64_t*)v2 = v5;
        objc_release(v6) ;
        objc_initWeak(sp - 0x38, x0) ;
        uint64_t v7 = *(uint64_t*)v2;
        local_60 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
        local_58 = global;
        local_50 = entry;
        local_48 = (uint64_t)&global;
        objc_copyWeak(sp - 0x40, sp - 0x38) ;
        objc_msgSend_notifyWithBlock(v7  ); 
        objc_destroyWeak(sp - 0x40) ;
        objc_destroyWeak(sp - 0x38) ;
        v3 = *(uint64_t*)v2;
    }
    v4 = objc_retain(v3) ;
    return objc_autoreleaseReturnValue(v4) ; 
}



void landing_pad(uint64_t x0) {
    objc_destroyWeak(x22 + 0x20) ;
    objc_destroyWeak(sp + 0x28) ;
    _Unwind_Resume(x0) ;
    __no_fallthrough(); 
}
