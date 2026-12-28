uint64_t _TodayViewController_startPingServers(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t local_40, local_38, local_78, local_70, local_60, local_58, local_50, local_48;
    extern uint64_t global, global;
    code_ptr_t local_68;
    local_40 = v9;
    local_38 = v8;
    uint64_t v1 = objc_retain(x2) ;
    objc_msgSend_setupNetworkView(x0  ); 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_pingIndicatorView(x0  )) ; 
    objc_msgSend_startAnimating(v2  ); 
    CFAbsoluteTimeGetCurrent(objc_release(v2) ) ;
    uint128_t v3 = __result_v0();
    uint64_t v4 = global;
    uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v4  /* PingManager */ )) ; 
    uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_allKeys(v1  )) ; 
    local_78 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
    local_70 = global;
    local_68 = entry;
    local_60 = (uint64_t)&global;
    local_58 = v1;
    local_50 = x0;
    local_48 = v3;
    uint64_t v7 = objc_retain(v1) ;
    objc_msgSend_pingServerIds_withBlock(v5  ); 
    objc_release(v6) ;
    objc_release(v5) ;
    objc_release(local_58) ;
    return objc_release(v7) ;
}
