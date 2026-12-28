uint64_t _TodayViewController_servers(uint64_t x0) {
    uint64_t local_50, local_48;
    extern uint64_t global;
    extern int32_t global, global;
    uint64_t v4;
    local_50 = v9;
    local_48 = v8;
    uint64_t v1 = objc_msgSend_isServersNeeded(); 
    if ((v1 & 1) == 0) {
        uint64_t v2 = x0 + (uint64_t)global;
        uint64_t v3 = *(uint64_t*)v2;
        *(uint64_t*)v2 = 0;
        objc_release(v3) ;
        v4 = *(uint64_t*)&__NSArray0__ /* 0, import pointer */;
        objc_storeStrong(x0 + (uint64_t)global, v4) ;
        return objc_retainAutoreleaseReturnValue(v4) ; 
    }
    uint64_t v5 = x0 + (uint64_t)global;
    uint64_t v6 = *(uint64_t*)v5;
    if (objc_msgSend_count(v6  ) == 0) { 
        uint64_t v7 = global;
        uint64_t v8 = objc_retainAutoreleasedReturnValue(objc_msgSend_mainScreen(v7  /* UIScreen */ )) ; 
        CGRectGetHeight(objc_msgSend_bounds(v8  )) ; 
        objc_release(v8) ;
        uint64_t v9 = objc_retainAutoreleasedReturnValue(objc_msgSend_widgetManager(x0  )) ; 
        uint64_t v10 = objc_retainAutoreleasedReturnValue(objc_msgSend_currentServerId(x0  )) ; 
        uint64_t v11 = objc_retainAutoreleasedReturnValue(objc_msgSend_fetchWidgetServers_uuid(v9  )) ; 
        uint64_t v12 = *(uint64_t*)v5;
        *(uint64_t*)v5 = v11;
        objc_release(v12) ;
        objc_release(v10) ;
        objc_release(v9) ;
    }
    v4 = *(uint64_t*)v5;
    return objc_retainAutoreleaseReturnValue(v4) ; 
}
