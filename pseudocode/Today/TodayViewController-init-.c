struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _TodayViewController_init(uint64_t x0) {
    extern uint64_t global, global;
    struct s_1 local_30;
    uint64_t v1 = global;
    local_30.field_0 = x0;
    local_30.field_8 = v1;
    uint64_t v2 = objc_msgSendSuper2(&local_30, "init") ; 
    if (v2 != 0) {
        objc_msgSend_setInBytes(v2  ); 
        objc_msgSend_setOutBytes(v2  ); 
        uint64_t v3 = global;
        uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_defaultCenter(v3  /* NSNotificationCenter */ )) ; 
        objc_msgSend_addObserver_selector_name_object(v4  ); 
        objc_release(v4) ;
    }
    return v2;
}
