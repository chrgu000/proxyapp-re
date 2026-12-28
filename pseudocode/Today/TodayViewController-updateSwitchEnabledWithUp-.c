uint64_t _TodayViewController_updateSwitchEnabledWithUp() {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_switchItem()) ; 
    objc_msgSend_setOn(v1  ); 
    return objc_release(v1) ; 
}
