uint64_t _Base64Codec_base64UrlEncodedStringFromBase64String(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByReplacingOccurrencesOfString_withString(x2  )) ; 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByReplacingOccurrencesOfString_withString(v1  )) ; 
    objc_release(v1) ;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByReplacingOccurrencesOfString_withString(v2  )) ; 
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
