struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _TodayViewController_dealloc(uint64_t x0) {
    extern uint64_t global, global, global;
    struct s_1 local_30;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_defaultCenter(v1  /* NSNotificationCenter */ )) ; 
    objc_msgSend_removeObserver(v2  ); 
    objc_release(v2) ;
    uint64_t v3 = global;
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v3  /* NetworkUsage */ )) ; 
    objc_msgSend_save(v4  ); 
    objc_release(v4) ;
    uint64_t v5 = global;
    local_30.field_0 = x0;
    local_30.field_8 = v5;
    return objc_msgSendSuper2(&local_30, "dealloc") ; 
}
