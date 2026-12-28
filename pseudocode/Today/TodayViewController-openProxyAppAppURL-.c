uint64_t _TodayViewController_openProxyAppAppURL(uint64_t x0, uint64_t x1) {
    uint64_t local_58, local_50, local_40, local_38;
    extern uint64_t global, global;
    code_ptr_t local_48;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_URLWithString(v1  /* NSURL */ )) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_extensionContext(x0  )) ; 
    local_58 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
    local_50 = global;
    local_48 = entry;
    local_40 = (uint64_t)&global;
    local_38 = x0;
    objc_msgSend_openURL_completionHandler(v3  ); 
    objc_release(v3) ;
    return objc_release(v2) ;
}
