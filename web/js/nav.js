(function () {
  var path = window.location.pathname;
  var isDocs = path.includes('/docs/') || path.endsWith('/docs');
  var isBlog = path.includes('/blog/') || path.endsWith('/blog');

  var prefix = '';
  var script = document.currentScript;
  if (script && script.src) {
    var match = script.src.match(/^(.*\/)js\/nav\.js(?:\?.*)?$/);
    if (match) {
      prefix = match[1];
    }
  }
  if (!prefix) {
    prefix = (isDocs || isBlog) ? '../' : '';
  }

  var currentFile = path.split('/').pop() || 'index.html';

  var links = [
    { name: 'Home', href: prefix + 'index.html', file: 'index.html' },
    { name: 'How to Play', href: prefix + 'how-to-play.html', file: 'how-to-play.html' },
    { name: 'Items', href: prefix + 'items.html', file: 'items.html' },
    { name: 'Achievements', href: prefix + 'achievements.html', file: 'achievements.html' },
    { name: 'Prestige', href: prefix + 'prestige.html', file: 'prestige.html' },
    { name: 'Lore', href: prefix + 'lore.html', file: 'lore.html' },
    { name: 'FAQ', href: prefix + 'faq.html', file: 'faq.html' },
    { name: 'Changelog', href: prefix + 'changelog.html', file: 'changelog.html' },
    { name: 'Devlog', href: prefix + 'blog.html', file: 'blog.html' },
    { name: 'Docs', href: prefix + 'docs/index.html', file: 'index.html', isDocs: true }
  ];

  var navHtml = '<div class="wrap">';
  navHtml += '<a href="' + prefix + 'index.html" class="site-title">SUPER GAMBLING II <span class="star">★</span></a>';
  navHtml += '<nav class="main-nav">';

  for (var i = 0; i < links.length; i++) {
    var link = links[i];
    var activeClass = '';
    
    if (link.isDocs) {
      if (isDocs) activeClass = ' class="active"';
    } else if (isBlog && link.name === 'Devlog') {
      activeClass = ' class="active"';
    } else if (!isDocs && !isBlog && currentFile === link.file) {
      activeClass = ' class="active"';
    }

    navHtml += '<a href="' + link.href + '"' + activeClass + '>' + link.name + '</a>';
  }

  navHtml += '</nav></div>';

  var header = document.querySelector('header.site-header');
  if (header) {
    header.innerHTML = navHtml;
  }
})();