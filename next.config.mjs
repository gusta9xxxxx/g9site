/** @type {import('next').NextConfig} */
const nextConfig = {
  // Do not silence type errors: shipping code that does not typecheck is a real risk.
  reactStrictMode: true,
  // Strip the `X-Powered-By: Next.js` header so we do not advertise the framework/version.
  poweredByHeader: false,
  images: {
    unoptimized: true,
  },
  /**
   * Static security headers, applied to every route.
   * The Content-Security-Policy is NOT here on purpose: it carries a per-request
   * nonce and is therefore built in `proxy.ts`.
   */
  async headers() {
    return [
      {
        source: '/(.*)',
        headers: [
          // Transport: force HTTPS for two years, subdomains included, HSTS preload eligible.
          {
            key: 'Strict-Transport-Security',
            value: 'max-age=63072000; includeSubDomains; preload',
          },
          // Content sniffing / framing: trust the declared MIME type, refuse to be embedded.
          { key: 'X-Content-Type-Options', value: 'nosniff' },
          { key: 'X-Frame-Options', value: 'DENY' },
          // Privacy: never leak the full URL to third-party origins.
          { key: 'Referrer-Policy', value: 'strict-origin-when-cross-origin' },
          // Powerful browser features: all denied, this site needs none of them.
          {
            key: 'Permissions-Policy',
            value:
              'camera=(), microphone=(), geolocation=(), payment=(), usb=(), magnetometer=(), accelerometer=(), gyroscope=()',
          },
          // Cross-origin isolation: cut window/document references and cross-site resource reads.
          { key: 'Cross-Origin-Opener-Policy', value: 'same-origin' },
          { key: 'Cross-Origin-Resource-Policy', value: 'same-origin' },
          // Side channels: no speculative DNS lookups, and keep the origin in its own agent cluster.
          { key: 'X-DNS-Prefetch-Control', value: 'off' },
          { key: 'Origin-Agent-Cluster', value: '?1' },
        ],
      },
    ]
  },
}

export default nextConfig
