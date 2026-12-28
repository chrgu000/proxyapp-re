uint64_t _TodayViewController_segmentedControlValueChanged(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t local_68, local_60, local_58, local_50;
    extern uint64_t global, global;
    uint64_t v1 = global;
    uint64_t v2 = objc_retain(x2) ;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedUserDefaults(v1  /* NSUserDefaults */ )) ; 
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKey(v3  )) ; 
    local_68 = (uint64_t)CFSTR("Config") /* 0 */;
    local_60 = (uint64_t)CFSTR("Proxy") /* 0 */;
    local_58 = (uint64_t)CFSTR("Direct") /* 0 */;
    local_50 = (uint64_t)CFSTR("Scene") /* 0 */;
    uint64_t v5 = global;
    uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_arrayWithObjects_count(v5  /* NSArray */ )) ; 
    objc_msgSend_selectedSegmentIndex(v2  ); 
    objc_release(v2) ;
    uint64_t v7 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectAtIndexedSubscript(v6  )) ; 
    uint64_t v8 = objc_msgSend_isEqualToString(v7  ); 
    if (!(v8 & 1)) {
        objc_msgSend_setObject_forKey(v3  ); 
        objc_msgSend_synchronize(v3  ); 
        entry(0x5ef, &global) ;
    }
    objc_release(v7) ;
    objc_release(v6) ;
    objc_release(v4) ;
    return objc_release(v3) ;
}
