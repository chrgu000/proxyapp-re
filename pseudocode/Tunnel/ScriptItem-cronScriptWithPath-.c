uint64_t _ScriptItem_cronScriptWithPath(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t local_38, local_68, local_60, local_50, local_48, local_58, local_40;
    extern uint64_t global, global, global;
    local_38 = *(uint64_t*)&__stack_chk_guard /* 0, import pointer */;
    uint64_t v1 = global;
    uint64_t v2 = objc_retain(x2) ;
    uint64_t v3 = objc_alloc(v1 /* ScriptItem */) ;
    local_68 = (uint64_t)CFSTR("type") /* 0 */;
    local_60 = (uint64_t)CFSTR("script-path") /* 0 */;
    local_50 = (uint64_t)CFSTR("cron") /* 0 */;
    local_48 = v2;
    local_58 = (uint64_t)CFSTR("timeout") /* 0 */;
    uint64_t v4 = global;
    uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_numberWithInt(v4  /* NSNumber */ )) ; 
    local_40 = v5;
    uint64_t v6 = global;
    uint64_t v7 = objc_retainAutoreleasedReturnValue(objc_msgSend_dictionaryWithObjects_forKeys_count(v6  /* NSDictionary */ )) ; 
    objc_release(v2) ;
    uint64_t v8 = objc_msgSend_initWithDictionary(v3  ); 
    objc_release(v7) ;
    objc_release(v5) ;
    if (*(uint64_t*)&__stack_chk_guard /* 0, import pointer */ != local_38) {
        __stack_chk_fail();
        __no_fallthrough(); 
    }
    return objc_autoreleaseReturnValue(v8) ; 
}
