struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x30];
};

uint64_t _ScriptItem_init(uint64_t x0) {
    extern uint64_t global, global;
    struct s_1 local_40;
    uint64_t v1 = global;
    local_40.field_0 = x0;
    local_40.field_8 = v1;
    uint64_t v2 = objc_msgSendSuper2(&local_40, "init") ; 
    if (v2 != 0) {
        uint64_t v3 = global;
        uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_UUID(v3  /* NSUUID */ )) ; 
        uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_UUIDString(v4  )) ; 
        objc_msgSend_setUuid(v2  ); 
        objc_release(v5) ;
        objc_release(v4) ;
        uint64_t v6 = dispatch_semaphore_create(1) ;
        objc_msgSend_setLock(v2  ); 
        objc_release(v6) ;
        objc_msgSend_setSchedulingEnabled(v2  ); 
    }
    return v2;
}
