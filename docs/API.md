# API

## Webhook
`GET /notify?token=TOKEN&text=Hello`

Shows up to 40 characters on screen. The token is shown at the bottom of `/more`. Works from the same network.

```bash
curl "http://DEVICE_IP/notify?token=TOKEN&text=Build+passed"
```

## Status
`GET /s` returns food, joy, energy, mode, sleep, best score and enabled apps as JSON.

## Commands
`POST /c?a=ACTION&v=VALUE`, for example `a=feed`, `a=mode&v=1`, `a=msg&v=Hi`, `a=timer&v=10`.
