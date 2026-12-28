uint64_t _TodayViewController_removeTunnelProvider(uint64_t x0, uint64_t x1) {
    extern uint64_t global;
    uint64_t v1 = global;
    return objc_msgSend_loadAllFromPreferencesWithCompletionHandler(v1  /* NETunnelProviderManager */ );  
}
