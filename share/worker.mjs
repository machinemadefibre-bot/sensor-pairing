import snapshot from "./snapshot.json" with { type: "json" };

const { commit, files, chunkSize, zipSize } = snapshot;
const headers = {
  "Cache-Control": "private, no-store",
  "Content-Security-Policy": "default-src 'none'; style-src 'unsafe-inline'; frame-ancestors 'none'; base-uri 'none'; form-action 'none'",
  "Referrer-Policy": "no-referrer",
  "X-Content-Type-Options": "nosniff",
  "X-Robots-Tag": "noindex, nofollow, noarchive"
};
const escape = s => s.replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;");
const sizeLabel = n => n < 1024 ? n + " B" : n < 1048576 ? Math.ceil(n / 1024) + " KB" : (n / 1048576).toFixed(1) + " MB";
const dirs = new Map([["", 0]]);
for (const [path] of files) {
  for (let i = path.indexOf("/"); i >= 0; i = path.indexOf("/", i + 1)) {
    const key = path.slice(0, i + 1);
    if (!dirs.has(key)) dirs.set(key, dirs.size);
  }
}
const paths = [...dirs.keys()];
const link = (route, label) => `<a href="?v=${commit}&amp;p=${route}">${escape(label)}</a>`;

function directory(prefix) {
  let crumbs = link("", "sensor-pairing");
  let current = "";
  for (const part of prefix.split("/").slice(0, -1)) {
    current += part + "/";
    crumbs += " / " + link("d" + dirs.get(current), part);
  }
  let rows = "";
  for (const [path, id] of dirs) {
    const tail = path.slice(prefix.length);
    if (path.startsWith(prefix) && tail && tail.indexOf("/") === tail.length - 1)
      rows += `<li><strong>${link("d" + id, tail)}</strong></li>`;
  }
  files.forEach(([path, size, text], id) => {
    const name = path.slice(prefix.length);
    if (path.startsWith(prefix) && !name.includes("/"))
      rows += `<li>${link((text ? "t" : "f") + id, name)}<small>${sizeLabel(size)}</small>${link("f" + id, "下载")}</li>`;
  });
  return `<!doctype html><html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>${escape(prefix)}sensor-pairing</title><style>
:root{color-scheme:light dark;--ink:#202720;--paper:#fafbf7;--accent:#126748;--line:#d9dfd5}
@media(prefers-color-scheme:dark){:root{--ink:#ecede9;--paper:#161915;--accent:#92d8ad;--line:#343a32}}
body{background:var(--paper);color:var(--ink);font:15px/1.6 system-ui,sans-serif;max-width:960px;margin:5vh auto;padding:0 5vw}
a{color:var(--accent);text-decoration:none;overflow-wrap:anywhere}a:hover{text-decoration:underline}
header,li{display:flex;align-items:center;gap:1em;border-bottom:1px solid var(--line);padding:12px 0}
header{flex-wrap:wrap;justify-content:space-between}nav{font-size:19px;font-weight:600}
ul{padding:0;margin:0}small{margin-left:auto;white-space:nowrap;opacity:.7}li>a:last-child{white-space:nowrap}
</style><header><nav>${crumbs}</nav>${link("zip", "下载全部 · ZIP " + sizeLabel(zipSize))}</header><ul>${rows}</ul></html>`;
}

export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    const missing = () => new Response(null, { status: 404, headers });
    if (!env.SHARE_PATH || !["GET", "HEAD"].includes(request.method) ||
        ![`/${env.SHARE_PATH}`, `/${env.SHARE_PATH}/`].includes(url.pathname)) return missing();
    const params = url.searchParams;
    const route = params.get("p") || "";
    const head = request.method === "HEAD";
    if (!route || params.get("v") !== commit || /^d\d+$/.test(route)) {
      const path = params.get("v") === commit && route ? paths[Number(route.slice(1))] : "";
      if (path === undefined) return missing();
      return new Response(head ? null : directory(path), {
        headers: { ...headers, "Content-Type": "text/html; charset=utf-8" }
      });
    }
    const zip = route === "zip";
    const id = zip ? "zip" : Number(route.slice(1));
    if (!zip && (!/^[tf]\d+$/.test(route) || !files[id])) return missing();
    const [path, size, text] = zip ? ["sensor-pairing.zip", zipSize, false] : files[id];
    const preview = route.startsWith("t") && text;
    const name = encodeURIComponent(path.split("/").pop()).replaceAll("'", "%27");
    const responseHeaders = {
      ...headers,
      "Content-Type": preview ? "text/plain; charset=utf-8" : "application/octet-stream",
      "Content-Disposition": preview ? "inline" : "attachment; filename*=UTF-8''" + name
    };
    if (head || !size) return new Response(null, { headers: responseHeaders });
    const chunk = n => env.ASSETS.fetch(new URL(`/${id}-${n}.bin`, url.origin).href);
    const first = await chunk(0);
    if (!first.ok) return missing();
    if (size <= chunkSize) return new Response(first.body, { headers: responseHeaders });
    const stream = new FixedLengthStream(size);
    async function send() {
      for (let i = 0; i * chunkSize < size; ++i) {
        const part = i ? await chunk(i) : first;
        if (!part.ok) throw new Error("Missing asset");
        await part.body.pipeTo(stream.writable, { preventClose: (i + 1) * chunkSize < size });
      }
    }
    send().catch(error => stream.writable.abort(error));
    return new Response(stream.readable, { headers: responseHeaders });
  }
};
