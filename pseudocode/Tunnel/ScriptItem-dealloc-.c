struct s_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _ScriptItem_dealloc(struct s_1 *x0) {
    extern uint64_t global;
    struct s_2 local_30;
    if (x0->field_8 != 0) {
        free(x0->field_8);
        x0->field_8 = 0;
    }
    if (x0->field_18 != 0) {
        free(x0->field_18);
        x0->field_18 = 0;
    }
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_message(x0  )) ; 
    objc_release(v1) ;
    if (v1 != 0) {
        uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_message(x0  )) ; 
        objc_msgSend_invalidate(v2  ); 
        objc_release(v2) ;
        objc_msgSend_setMessage(x0  ); 
    }
    if (x0->field_10 != 0) {
        pcre_free_study(x0->field_10) ;
        x0->field_10 = 0;
    }
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_crontab(x0  )) ; 
    objc_release(v3) ;
    if (v3 != 0) {
        uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_crontab(x0  )) ; 
        dispatch_source_cancel(v4) ;
        objc_release(v4) ;
        objc_msgSend_setCrontab(x0  ); 
    }
    uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_updater(x0  )) ; 
    objc_release(v5) ;
    if (v5 != 0) {
        uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_updater(x0  )) ; 
        dispatch_source_cancel(v6) ;
        objc_release(v6) ;
        objc_msgSend_setUpdater(x0  ); 
    }
    uint64_t v7 = global;
    local_30.field_0 = (uint64_t)x0;
    local_30.field_8 = v7;
    return objc_msgSendSuper2(&local_30, "dealloc") ; 
}
