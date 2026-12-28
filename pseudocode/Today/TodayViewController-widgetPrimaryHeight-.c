/*double*/ uint64_t _TodayViewController_widgetPrimaryHeight() {
    uint64_t local_30, local_28;
    local_30 = v9;
    local_28 = v8;
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_extensionContext()) ; 
    objc_msgSend_widgetMaximumSizeForDisplayMode(v1  ); 
    uint128_t v2 = __result_v1();
    uint128_t v3 = __aarch64_float_bits64_add__v8(src1=v2, src2=0xc046000000000000, fpcr=fpcr);
    objc_release(v1) ;
    return /*double*/ (uint64_t)v3;
}
