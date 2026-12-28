uint64_t entry(uint64_t x0, uint64_t x1) {
    extern uint64_t global;
    uint64_t v1 = objc_autoreleasePoolPush();
    uint64_t v2 = objc_opt_class(global /* AppDelegate */) ;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(NSStringFromClass(v2) ) ;
    uint64_t v4 = UIApplicationMain(x0, x1, 0, v3) ;
    objc_release(v3) ;
    objc_autoreleasePoolPop(v1) ;
    return v4;
}
