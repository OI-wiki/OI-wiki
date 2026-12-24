sessionStorage.setItem("commitHash", "{commitHash}"); // commit hash injected here, see: scripts/pre-build/install-feedback-sys-frontend

function isDarkMode() {
  const scheme = document.body.getAttribute("data-md-color-scheme");
  if (scheme) return scheme !== "default";
  return window.matchMedia("(prefers-color-scheme: dark)").matches;
}

function matchColor() {
  document.documentElement.classList.toggle("review_dark_mode", isDarkMode());
}

function hookMkdocsMaterial() {
  document.querySelector(".md-header__option").addEventListener("click", e => {
    if (!(e.target instanceof HTMLInputElement)) return;
    setTimeout(matchColor, 0); // wait for the theme to be applied
  });
  window.matchMedia("(prefers-color-scheme: dark)").addEventListener("change", () => {
    setTimeout(matchColor, 0); // follow live OS light / dark switches in auto mode
  });
}

hookMkdocsMaterial();

document$.subscribe(function () {
  matchColor();

  globalThis["OIWikiFeedbackSysFrontend"] instanceof Object &&
    OIWikiFeedbackSysFrontend.setupReview instanceof Function &&
    OIWikiFeedbackSysFrontend.setupReview(document.body, {
      apiEndpoint: "{apiEndpoint}" // api endpoint injected here, see: scripts/pre-build/install-feedback-sys-frontend
    });
});
