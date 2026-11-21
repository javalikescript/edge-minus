// ==UserScript==
// @name         Eruda 
// @version      1.0
// @description  Load Eruda 3.4.3 Console for Mobile Browsers    
// @match        <all_urls>
// ==/UserScript==

(function () {
    const script = document.createElement("script");
    script.src = "https://cdnjs.cloudflare.com/ajax/libs/eruda/3.4.3/eruda.min.js";
    script.type = "text/javascript";
    script.async = true;
    script.onload = function () {
        console.log("Eruda loaded successfully");
        eruda.init();
        console.log("Eruda initialized");
    };
    script.onerror = function () {
        console.error("Failed to load Eruda");
    };
    document.head.appendChild(script);
})();