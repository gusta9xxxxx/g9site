import { NextResponse, type NextRequest } from 'next/server'

/**
 * Content-Security-Policy com nonce por request (padrão oficial do Next.js para App Router).
 *
 * A convenção do arquivo é `proxy` desde o Next 16 — é o antigo `middleware`, mesmo
 * contrato de request/response, apenas renomeado.
 *
 * Como funciona:
 *  1. geramos um nonce novo a cada request;
 *  2. injetamos o nonce no request header `x-nonce` para que o render (RSC/Server Components)
 *     possa lê-lo — o Next.js reconhece esse mecanismo e nonce-eia automaticamente os
 *     <script> que ele mesmo emite (bundles e payload de hydration);
 *  3. devolvemos a CSP na resposta.
 *
 * Sobre `'unsafe-inline'`: ele sobrevive APENAS em `style-src`. O Tailwind v4 e o próprio
 * Next.js injetam CSS inline (critical CSS em <style>, além de `style=""` de animações do
 * motion/react) e não existe forma confiável de nonce-ar todos esses casos — `style=""`
 * em particular NÃO é coberto por nonce, só por `'unsafe-inline'`. O risco é baixo:
 * CSS injection não executa script. Em `script-src` nada de inline é permitido; ali
 * valem só o nonce + `'strict-dynamic'`.
 */
export function proxy(request: NextRequest) {
  const isDev = process.env.NODE_ENV !== 'production'

  // btoa e randomUUID (Web Crypto API) são globais tanto no edge quanto no Node runtime.
  const nonce = btoa(crypto.randomUUID())

  const csp = [
    `default-src 'self'`,
    // 'strict-dynamic' faz o browser confiar em scripts inseridos por um script já confiável
    // (é assim que o @vercel/analytics injeta o script dele: document.createElement('script')).
    // O host va.vercel-scripts.com fica listado como fallback para browsers sem CSP3, onde
    // 'strict-dynamic' é ignorado. 'unsafe-eval' só em dev, exigido pelo HMR do Next.
    `script-src 'self' 'nonce-${nonce}' 'strict-dynamic' https://va.vercel-scripts.com${
      isDev ? ` 'unsafe-eval'` : ''
    }`,
    // Ver justificativa de 'unsafe-inline' no bloco de comentário acima.
    `style-src 'self' 'unsafe-inline'`,
    `img-src 'self' blob: data:`,
    // next/font baixa e auto-hospeda as fontes do Google em build time: nada externo aqui.
    `font-src 'self'`,
    // Analytics em produção manda beacons para /_vercel/insights (mesma origem);
    // va.vercel-scripts.com cobre o script de debug. ws: é o HMR do Next em dev.
    `connect-src 'self' https://va.vercel-scripts.com${isDev ? ' ws:' : ''}`,
    `object-src 'none'`,
    `base-uri 'self'`,
    `form-action 'self'`,
    `frame-ancestors 'none'`,
    'upgrade-insecure-requests',
  ].join('; ')

  // CSP em header precisa vir sem quebras de linha.
  const contentSecurityPolicy = csp.replace(/\s{2,}/g, ' ').trim()

  const requestHeaders = new Headers(request.headers)
  requestHeaders.set('x-nonce', nonce)
  requestHeaders.set('Content-Security-Policy', contentSecurityPolicy)

  const response = NextResponse.next({
    request: { headers: requestHeaders },
  })
  response.headers.set('Content-Security-Policy', contentSecurityPolicy)

  return response
}

export const config = {
  matcher: [
    {
      // Assets estáticos e imagens não precisam de CSP e não devem consumir o proxy.
      source:
        '/((?!api|_next/static|_next/image|favicon.ico|.*\\.(?:svg|png|jpg|jpeg|gif|webp|ico)$).*)',
      // Prefetches não renderizam HTML visível; pular evita gerar nonce descartado.
      missing: [
        { type: 'header', key: 'next-router-prefetch' },
        { type: 'header', key: 'purpose', value: 'prefetch' },
      ],
    },
  ],
}
