# Ho-Ho-Shop

So the idea here is that in the page source code we have this function:
```js
function buildShelf() {
    const shelf = document.getElementById('shelf');
    for (const it of catalog) {
      const [nm, op] = look(it.id);
      const c = document.createElement('div');
      c.className = 'px-box item' + (it.id === 'golden-gift' ? ' golden gold' : '');
      const ic = PX.icon(nm, 3, op); ic.classList.add('bob'); ic.style.animationDelay = Math.random().toFixed(2) + 's';
      c.appendChild(ic);
      c.insertAdjacentHTML('beforeend', '<div class="nm"></div><div class="price"></div>' +
        '<div class="qty"><button type="button" class="px-btn blue small">-</button>' +
        '<input class="px-input" type="number" min="1" max="99" value="1">' +
        '<button type="button" class="px-btn blue small">+</button></div><button class="px-btn buy">Buy</button>');
      c.querySelector('.nm').textContent = it.name.toUpperCase();
      const pr = c.querySelector('.price');
      pr.appendChild(PX.icon('coin', 1, { frame: 0 })); pr.append(' ' + it.price);
      const input = c.querySelector('input');
      const [minus, plus] = c.querySelectorAll('.qty button');
      const clamp = () => { input.value = Math.max(1, Math.min(99, parseInt(input.value, 10) || 1)); };
      minus.onclick = () => { input.value = +input.value - 1; clamp(); PX.Sfx.play('click'); };
      plus.onclick = () => { input.value = +input.value + 1; clamp(); PX.Sfx.play('click'); };
      input.onchange = clamp;
      c.querySelector('.buy').onclick = () => { clamp(); buy(it, parseInt(input.value, 10), c); };
      shelf.appendChild(c);
    }
}
```
It is a big function and not relevant in the most part.
What it makes it relevant is this part:
```js
const clamp = () => { input.value = Math.max(1, Math.min(99, parseInt(input.value, 10) || 1)); };
```

This only executes if the browser makes the request.
But if we intercept the request in burp we can change the value it sends and put a negative value.
If we do so we can get added to our amount the products value.

So we do a request with `-1000` for `ELECTRIC TOY TRAIN` and then a `+1` request for the golden gift.
This way getting extra money and the flag.

flag: `T43CTF{h0_h0_h0_n3g4t1v3_qu4nt1ty_g0ld3n_g1ft}`