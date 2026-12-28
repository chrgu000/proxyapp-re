uint64_t _Base64Codec_base64StringFromBase64UrlEncodedString(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByReplacingOccurrencesOfString_withString(x2  )) ; 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByReplacingOccurrencesOfString_withString(v1  )) ; 
    objc_release(v1) ;
    uint64_t v3 = objc_msgSend_length(v2  ); 
    if ((v3 & 3) != 2 && (v3 & 3) != 3) {
        return objc_autoreleaseReturnValue(v2) ; 
    }
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByAppendingString(v2  )) ; 
    objc_release(v2) ;
    v2 = v4;
    return objc_autoreleaseReturnValue(v2) ; 
}
