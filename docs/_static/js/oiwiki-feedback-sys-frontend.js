sessionStorage.setItem("commitHash", "{commitHash}"); // commit hash injected here, see: scripts/pre-build/install-feedback-sys-frontend

const PALETTE_STORAGE_KEY = "/.__palette";

function readStoredPalette() {
  try {
    return JSON.parse(localStorage.getItem(PALETTE_STORAGE_KEY));
  } catch {
    return null;
  }
}

// Older visits stored light at index 0 and dark at index 1. After inserting the
// automatic palette at index 0, remap those saved indexes so the previous choice
// is preserved.
function migratePaletteIndex() {
  const palette = readStoredPalette();
  if (!palette || !palette.color) return;

  let nextIndex = palette.index;
  if (palette.color.media === "(prefers-color-scheme: light)" && palette.index === 0) {
    nextIndex = 1;
  } else if (palette.color.media === "(prefers-color-scheme: dark)" && palette.index === 1) {
    nextIndex = 2;
  }
  if (nextIndex === palette.index) return;

  palette.index = nextIndex;
  localStorage.setItem(PALETTE_STORAGE_KEY, JSON.stringify(palette));

  const input = document.getElementById(`__palette_${nextIndex}`);
  if (input instanceof HTMLInputElement && !input.checked) input.click();
}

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

migratePaletteIndex();
hookMkdocsMaterial();

document$.subscribe(function () {
  matchColor();

  globalThis["OIWikiFeedbackSysFrontend"] instanceof Object &&
    OIWikiFeedbackSysFrontend.setupReview instanceof Function &&
    OIWikiFeedbackSysFrontend.setupReview(document.body, {
      apiEndpoint: "{apiEndpoint}" // api endpoint injected here, see: scripts/pre-build/install-feedback-sys-frontend
    });
});
