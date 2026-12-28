uint64_t _TodayViewController_reloadServers(uint64_t x0) {
    uint64_t v1 = objc_msgSend_isServersNeeded(); 
    if ((uint32_t)v1 == 0) return v1;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_widgetManager(x0  )) ; 
    objc_msgSend_trigger(v2  ); 
    return objc_release(v2) ; 
}
