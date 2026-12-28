struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _TodayViewController_viewWillDisappear(uint64_t x0) {
    extern uint64_t global, global;
    struct s_1 local_30;
    uint64_t v1 = global;
    local_30.field_0 = x0;
    local_30.field_8 = v1;
    objc_msgSendSuper2(&local_30, "viewWillDisappear:") ; 
    uint64_t v2 = global;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v2  /* NetworkUsageMonitor */ )) ; 
    objc_msgSend_suspend(v3  ); 
    return objc_release(v3) ;
}
