uint64_t _TodayViewController_setupNetworkView(uint64_t x0) {
    uint64_t local_70, local_68, local_200, local_148, local_140, local_130, local_128, local_170, local_168, local_158, local_150, local_1e8, local_1e0, local_1f0, local_1f8, local_120, local_110, local_118, local_108, local_1d8, local_1d0, local_1c0, local_1b8;
    uint128_t local_190, local_180;
    extern uint64_t global, global, global, global, global, global, global, global, global, global;
    code_ptr_t local_138, local_160, local_1c8;
    uint64_t v16, v18, v22, v24;
    uint128_t v17, v19;
    local_70 = v9;
    local_68 = v8;
    uint64_t v1 = objc_opt_new(global /* UIView */) ;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_view(x0  )) ; 
    objc_msgSend_addSubview(v2  ); 
    objc_release(v2) ;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_headerView(x0  )) ; 
    objc_msgSend_setAlpha(v3  ); 
    objc_release(v3) ;
    uint64_t v4 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
    local_148 = v4;
    uint64_t v5 = global;
    local_140 = v5;
    local_138 = entry;
    local_130 = (uint64_t)&global;
    local_128 = x0;
    objc_unsafeClaimAutoreleasedReturnValue(objc_msgSend_mas_makeConstraints(v1  )) ; 
    uint64_t v6 = objc_alloc(global /* UIActivityIndicatorView */) ;
    uint64_t v7 = objc_msgSend_initWithActivityIndicatorStyle(v6  ); 
    objc_msgSend_setPingIndicatorView(x0  ); 
    objc_msgSend_setHidesWhenStopped(v7  ); 
    objc_msgSend_addSubview(v1  ); 
    local_170 = v4;
    local_168 = v5;
    local_160 = entry;
    local_158 = (uint64_t)&global;
    uint64_t v8 = objc_retain(v1) ;
    local_150 = v8;
    objc_unsafeClaimAutoreleasedReturnValue(objc_msgSend_mas_makeConstraints(v7  )) ; 
    uint64_t v9 = global;
    uint64_t v10 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v9  /* NetworkMonitor */ )) ; 
    uint64_t v11 = objc_retainAutoreleasedReturnValue(objc_msgSend_ssid(v10  )) ; 
    objc_release(v10) ;
    uint64_t v12 = objc_retainAutoreleasedReturnValue(objc_msgSend_lookupAddresses(x0  )) ; 
    uint64_t v13 = objc_msgSend_length(v11  ); 
    local_1e8 = v8;
    local_1e0 = v7;
    if (v13 == 0) {
        uint64_t v14 = global;
        uint64_t v15 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v12  )) ; 
        local_200 = v15;
        v16 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithFormat(v14  /* NSString */ )) ; 
        objc_release(v15) ;
        v17 = __insert64_into128_at0(0, v5);
    } else {
        v18 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v12  )) ; 
        v19 = __insert64_into128_at0(0, v5);
        if (v18 == 0) {
            local_1f0 = v11;
            uint128_t v20 = 0;
            local_190 = local_180 = *(uint128_t*)(sp - 0x1b0) = *(uint128_t*)(sp - 0x1a0) = v20;
            uint64_t v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_allKeys(v12  )) ; 
            v22 = objc_msgSend_countByEnumeratingWithState_objects_count(v21  ); 
            if (v22 == 0) {
                v18 = 0;
            } else {
                uint64_t v23 = *(uint64_t*)(*(uint64_t*)(sp - 0x1a0));
                v18 = 0;
                do {
                    v24 = 0;
                    do {
                        if (*(uint64_t*)(*(uint64_t*)(sp - 0x1a0)) != v23) {
                            objc_enumerationMutation(v21) ;
                            v19 = __insert64_into128_at0(0, (uint64_t)v19);
                        }
                        uint64_t v25 = *(uint64_t*)(*(uint64_t*)(sp - 0x1a8) + v24 * 8);
                        uint32_t v26 = objc_msgSend_hasPrefix(v25  ); 
                        v19 = __insert64_into128_at0(0, (uint64_t)v19);
                        if (v26 != 0) {
                            uint64_t v27 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v12  )) ; 
                            objc_release(v18) ;
                            v18 = v27;
                        }
                        v24 = v24 + 1;
                    } while (v22 != v24);
                    v22 = objc_msgSend_countByEnumeratingWithState_objects_count(v21  ); 
                } while (v22 != 0);
            }
            objc_release(v21) ;
            v19 = __insert64_into128_at0(0, (uint64_t)v19);
            v11 = local_1f0;
        }
        uint64_t v28 = global;
        local_200 = v11;
        local_1f8 = v18;
        v16 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithFormat(v28  /* NSString */ )) ; 
        objc_release(v18) ;
        v17 = __insert64_into128_at0(0, (uint64_t)v19);
    }
    local_120 = *(uint64_t*)&NSFontAttributeName /* 0, import pointer */;
    uint64_t v29 = global;
    uint64_t v30 = objc_retainAutoreleasedReturnValue(objc_msgSend_systemFontOfSize(v29  /* UIFont */ )) ; 
    local_110 = v30;
    local_118 = *(uint64_t*)&NSForegroundColorAttributeName /* 0, import pointer */;
    uint64_t v31 = objc_retainAutoreleasedReturnValue(objc_msgSend_primaryColor(x0  )) ; 
    local_108 = v31;
    uint64_t v32 = global;
    local_1f0 = objc_retainAutoreleasedReturnValue(objc_msgSend_dictionaryWithObjects_forKeys_count(v32  /* NSDictionary */ )) ; 
    objc_release(v31) ;
    objc_release(v30) ;
    uint64_t v33 = objc_alloc(global /* NSMutableAttributedString */) ;
    uint64_t v34 = objc_msgSend_initWithString_attributes(v33  ); 
    uint64_t v35 = global;
    uint64_t v36 = objc_retainAutoreleasedReturnValue(objc_msgSend_systemFontOfSize(v35  /* UIFont */ )) ; 
    objc_msgSend_length(v11  ); 
    objc_msgSend_length(v16  ); 
    objc_msgSend_length(v11  ); 
    objc_msgSend_addAttribute_value_range(v34  ); 
    objc_release(v36) ;
    uint64_t v37 = global;
    uint64_t v38 = objc_retainAutoreleasedReturnValue(objc_msgSend_primaryColor(x0  )) ; 
    uint64_t v39 = objc_retainAutoreleasedReturnValue(objc_msgSend_imageWithIcon_iconColor_iconSize_imageSize(v37  /* FontIcon */ )) ; 
    objc_release(v38) ;
    uint64_t v40 = global;
    uint64_t v41 = objc_retainAutoreleasedReturnValue(objc_msgSend_buttonWithType(v40  /* UIButton */ )) ; 
    objc_msgSend_setContentHorizontalAlignment(v41  ); 
    objc_msgSend_setTitleEdgeInsets(v41  ); 
    uint64_t v42 = objc_retainAutoreleasedReturnValue(objc_msgSend_titleLabel(v41  )) ; 
    objc_msgSend_setLineBreakMode(v42  ); 
    objc_release(v42) ;
    uint64_t v43 = objc_retainAutoreleasedReturnValue(objc_msgSend_titleLabel(v41  )) ; 
    objc_msgSend_setTextAlignment(v43  ); 
    objc_release(v43) ;
    objc_msgSend_setImage_forState(v41  ); 
    objc_msgSend_setAttributedTitle_forState(v41  ); 
    uint64_t v44 = local_1e8;
    objc_msgSend_addSubview(v44  ); 
    local_1d8 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
    local_1d0 = v17;
    local_1c8 = entry;
    local_1c0 = (uint64_t)&global;
    local_1b8 = v44;
    uint64_t v45 = objc_retain(v44) ;
    objc_unsafeClaimAutoreleasedReturnValue(objc_msgSend_mas_makeConstraints(v41  )) ; 
    objc_release(local_1b8) ;
    objc_release(v41) ;
    objc_release(v39) ;
    objc_release(v34) ;
    objc_release(local_1f0) ;
    objc_release(v12) ;
    objc_release(v16) ;
    objc_release(v11) ;
    objc_release(local_150) ;
    objc_release(local_1e0) ;
    return objc_release(v45) ;
}
