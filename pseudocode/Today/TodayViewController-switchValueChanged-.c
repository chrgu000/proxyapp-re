uint64_t _TodayViewController_switchValueChanged(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint8_t local_28;
    uint64_t local_50, local_48, local_38, local_30;
    extern uint64_t global, global;
    code_ptr_t local_40;
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_msgSend_busy(x0  ); 
    if (!(v2 & 1)) {
        objc_msgSend_setBusy(x0  ); 
        uint8_t v3 = objc_msgSend_isOn(v1  ); 
        uint64_t v4 = global;
        local_50 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
        local_48 = global;
        local_40 = entry;
        local_38 = (uint64_t)&global;
        local_28 = v3;
        local_30 = x0;
        objc_msgSend_loadAllFromPreferencesWithCompletionHandler(v4  /* NETunnelProviderManager */ ); 
    }
    return objc_release(v1) ;
}
