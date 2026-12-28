struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x60];
};

uint64_t _ConfigUploadViewController_setupTableViewManager(uint64_t x0) {
    uint64_t local_b0, local_a0, local_98, local_88;
    extern uint64_t global, global, global, global, global, global, global, global;
    code_ptr_t local_90;
    struct s_1 local_70;
    uint64_t v1 = global;
    local_70.field_0 = x0;
    local_70.field_8 = v1;
    objc_msgSendSuper2(&local_70, "setupTableViewManager") ; 
    uint64_t v2 = global;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_section(v2  /* RETableViewSection */ )) ; 
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_tableViewManager(x0  )) ; 
    objc_msgSend_addSection(v4  ); 
    objc_release(v4) ;
    uint64_t v5 = global;
    uint64_t v6 = global;
    uint64_t v7 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v6  /* Bundle */ )) ; 
    uint64_t v8 = objc_retainAutoreleasedReturnValue(objc_msgSend_localizedStringForKey(v7  )) ; 
    uint64_t v9 = objc_retainAutoreleasedReturnValue(objc_msgSend_itemWithTitle(v5  /* RETableViewItem */ )) ; 
    objc_release(v8) ;
    objc_release(v7) ;
    objc_msgSend_addItem(v3  ); 
    uint64_t v10 = global;
    uint64_t v11 = global;
    uint64_t v12 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v11  /* Bundle */ )) ; 
    uint64_t v13 = objc_retainAutoreleasedReturnValue(objc_msgSend_localizedStringForKey(v12  )) ; 
    uint64_t v14 = objc_retainAutoreleasedReturnValue(objc_msgSend_webUploader(x0  )) ; 
    uint64_t v15 = objc_retainAutoreleasedReturnValue(objc_msgSend_serverURL(v14  )) ; 
    local_b0 = v15;
    uint64_t v16 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithFormat(v10  /* NSString */ )) ; 
    objc_release(v15) ;
    objc_release(v14) ;
    objc_release(v13) ;
    objc_release(v12) ;
    uint64_t v17 = global;
    uint64_t v18 = objc_retainAutoreleasedReturnValue(objc_msgSend_itemWithTitle(v17  /* RETableViewItem */ )) ; 
    objc_release(v9) ;
    objc_initWeak(sp - 0x78, x0) ;
    local_a0 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
    local_98 = global;
    local_90 = entry;
    local_88 = (uint64_t)&global;
    objc_copyWeak(sp - 0x80, sp - 0x78) ;
    objc_msgSend_setCopyHandler(v18  ); 
    objc_msgSend_addItem(v3  ); 
    uint64_t v19 = global;
    uint64_t v20 = global;
    uint64_t v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v20  /* Bundle */ )) ; 
    uint64_t v22 = objc_retainAutoreleasedReturnValue(objc_msgSend_localizedStringForKey(v21  )) ; 
    uint64_t v23 = objc_retainAutoreleasedReturnValue(objc_msgSend_itemWithTitle(v19  /* RETableViewItem */ )) ; 
    objc_release(v18) ;
    objc_release(v22) ;
    objc_release(v21) ;
    objc_msgSend_addItem(v3  ); 
    uint64_t v24 = objc_alloc(global /* WifiView */) ;
    uint64_t v25 = objc_msgSend_initWithFrame(v24  ); 
    uint64_t v26 = global;
    uint64_t v27 = objc_retainAutoreleasedReturnValue(objc_msgSend_colorWithRed_green_blue_alpha(v26  /* UIColor */ )) ; 
    objc_msgSend_setTintColor(v25  ); 
    objc_release(v27) ;
    objc_msgSend_setSize(v25  ); 
    uint64_t v28 = objc_retainAutoreleasedReturnValue(objc_msgSend_tableView(x0  )) ; 
    objc_msgSend_setTableHeaderView(v28  ); 
    objc_release(v28) ;
    objc_msgSend_startAnimating(v25  ); 
    objc_release(v25) ;
    objc_destroyWeak(sp - 0x80) ;
    objc_destroyWeak(sp - 0x78) ;
    objc_release(v16) ;
    objc_release(v23) ;
    return objc_release(v3) ;
}



void landing_pad(uint64_t x0) {
    objc_destroyWeak(x26 + 0x20) ;
    objc_destroyWeak(sp + 0x38) ;
    _Unwind_Resume(x0) ;
    __no_fallthrough(); 
}



void landing_pad(uint64_t x0) {
    objc_destroyWeak(x26 + 0x20) ;
    objc_destroyWeak(sp + 0x38) ;
    _Unwind_Resume(x0) ;
    __no_fallthrough(); 
}



void landing_pad(uint64_t x0) {
    objc_destroyWeak(x26 + 0x20) ;
    objc_destroyWeak(sp + 0x38) ;
    _Unwind_Resume(x0) ;
    __no_fallthrough(); 
}
