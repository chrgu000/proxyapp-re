struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _TodayViewController_viewWillAppear(uint64_t x0) {
    extern uint64_t global, global, global;
    struct s_1 local_30;
    uint64_t v1 = global;
    local_30.field_0 = x0;
    local_30.field_8 = v1;
    objc_msgSendSuper2(&local_30, "viewWillAppear:") ; 
    if ((uint32_t)entry(objc_msgSend_updateSwitchEnabled(x0  ))  != 0) { 
        uint64_t v2 = global;
        uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v2  /* ServerNotify */ )) ; 
        objc_msgSend_notify(v3  ); 
        objc_release(v3) ;
    }
    if ((uint32_t)objc_msgSend_viewDidAppeared(x0  ) != 0) objc_msgSend_reloadServers(x0  );  
    uint64_t v4 = global;
    uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v4  /* NetworkUsage */ )) ; 
    objc_msgSend_resume(v5  ); 
    objc_release(v5) ;
    return objc_msgSend_setViewDidAppeared(x0  ); 
}
