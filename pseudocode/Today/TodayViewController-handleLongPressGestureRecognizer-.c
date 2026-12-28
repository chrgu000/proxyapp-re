struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint8_t pad_30[0x40];
};

uint64_t _TodayViewController_handleLongPressGestureRecognizer(uint64_t x0, uint64_t x1, uint64_t x2) {
    extern uint64_t global;
    struct s_1 local_70;
    uint64_t v2;
    uint64_t v1 = objc_retain(x2) ;
    if (objc_msgSend_state(v1  ) == 1) { 
        v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_headerView(x0  )) ; 
        objc_msgSend_alpha(v2  ); 
        uint128_t v3 = __result_v0();
        if (__float_oeq((uint64_t)v3, 0.0, fpcr)) {
            objc_release(v2) ;
        } else {
            uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_servers(x0  )) ; 
            uint64_t v5 = objc_msgSend_count(v4  ); 
            objc_release(v4) ;
            objc_release(v2) ;
            if (v5 != 0) {
                local_70.field_0 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
                local_70.field_8 = global;
                local_70.field_10 = (uint64_t)entry;
                local_70.field_18 = (uint64_t)&global;
                local_70.field_20 = objc_retain(v1) ;
                local_70.field_28 = x0;
                entry(0x5ef, &local_70) ;
                v2 = local_70.field_20;
                objc_release(v2) ;
            }
        }
    }
    return objc_release(v1) ;
}
