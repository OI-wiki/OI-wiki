MathJax = {
  svg: {
    fontCache: "local"
  }
};

document$.subscribe(function () {
  MathJax.typesetPromise();
});
