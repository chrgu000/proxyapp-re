uint64_t _TodayViewController_lookupAddresses() {
    struct ifaddrs *local_60;
    uint64_t local_58;
    extern uint64_t global, global;
    uint64_t v10, v11, v12, v13;
    const void *v9;
    struct ifaddrs *v3;
    struct ifaddrs *v4;
    local_58 = *(uint64_t*)&__stack_chk_guard /* 0, import pointer */;
    uint32_t v1 = getifaddrs(&local_60);
    uint64_t v2 = objc_opt_new(global /* NSMutableDictionary */) ;
    if (v1 == 0) {
        __chkstk_darwin(v2) ;
        v3 = local_60;
        if (v3 == 0) {
            v4 = 0;
        } else {
            do {
                if ((*(uint32_t*)((uint64_t)v3 + 0x10) & 9) == 1) {
                    uint64_t v5 = global;
                    uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithUTF8String(v5  /* NSString */ )) ; 
                    uint64_t v7 = *(uint64_t*)((uint64_t)v3 + 0x18);
                    if (v7 != 0) {
                        uint32_t v8 = *(uint8_t*)(v7 + 1);
                        if (v8 == 0x1e) {
                            v9 = v7 + 8;
                            v10 = 0x1e;
                            v11 = 0x2e;
                            if (inet_ntop(v10, v9, sp - 0x90, v11) != 0) {
                                v12 = global;
                                v13 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithUTF8String(v12  /* NSString */ )) ; 
                                objc_msgSend_setObject_forKeyedSubscript(v2  ); 
                                objc_release(v13) ;
                            }
                        } else if (v8 == 2) {
                            v9 = v7 + 4;
                            v10 = 2;
                            v11 = 0x10;
                            if (inet_ntop(v10, v9, sp - 0x90, v11) != 0) {
                                v12 = global;
                                v13 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithUTF8String(v12  /* NSString */ )) ;
                                objc_msgSend_setObject_forKeyedSubscript(v2  );
                                objc_release(v13) ;
                            }
                        }
                    }
                    objc_release(v6) ;
                }
                v3 = (struct ifaddrs *)*(uint64_t*)v3;
            } while (v3 != 0);
            v4 = local_60;
        }
        freeifaddrs(v4);
    }
    if (*(uint64_t*)&__stack_chk_guard /* 0, import pointer */ != local_58) {
        __stack_chk_fail();
        __no_fallthrough(); 
    }
    return _objc_autoreleaseReturnValue(v2); 
}
