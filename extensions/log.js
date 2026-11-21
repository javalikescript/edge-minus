// ==UserScript==
// @name         Log
// @version      1.0
// @description  Log console in EdgeMinus logs  
// @match        <all_urls>
// ==/UserScript==

(function () {
  if (!console || !edgeMinus || typeof edgeMinus.log !== "function" || typeof edgeMinus.status !== "function") {
    return;
  }
  var consoleMethods = ["log", "info", "warn", "error", "debug", "trace", "dir", "table"];
  function toString(value) {
    if (typeof value === "string") {
      return value;
    }
    try {
      var json = JSON.stringify(value);
      return typeof json === "undefined" ? String(value) : json;
    } catch (e) {
      return String(value);
    }
  }
  consoleMethods.forEach(function (method) {
    console[method] = function () {
      var args = ["console", method];
      for (var i = 0; i < arguments.length; i++) {
        args.push(toString(arguments[i]));
      }
      edgeMinus.log(args.join(" "));
    };
  });
  window.onerror = function (message, source, lineno, colno, error) {
    var message = "Error: '" + message + "' in " + source + " at " + lineno + ":" + colno + "; " + toString(error);
    edgeMinus.log(message);
    edgeMinus.status(message);
    return true;
  };
  console.info("EdgeMinus console logging initialized");
})();
