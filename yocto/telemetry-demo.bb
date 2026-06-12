SUMMARY = "Telemetry demo agent"
DESCRIPTION = "Neutral C++ telemetry agent used as a public Yocto integration example."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSE;md5=e3739cb849a7f8089d9be58707ef2e34"

SRC_URI = "git://github.com/SmartFlowSolution/telemetry-demo.git;protocol=https;branch=main"
SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git"

inherit cmake systemd

DEPENDS += "sqlite3"

SYSTEMD_SERVICE:${PN} = "telemetry-demo.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${S}/packaging/telemetry-demo.service ${D}${systemd_system_unitdir}/telemetry-demo.service

    install -d ${D}${nonarch_libdir}/tmpfiles.d
    install -m 0644 ${S}/packaging/tmpfiles.d/telemetry-demo.conf ${D}${nonarch_libdir}/tmpfiles.d/telemetry-demo.conf

    install -d ${D}${nonarch_libdir}/sysusers.d
    install -m 0644 ${S}/packaging/sysusers.d/telemetry-demo.conf ${D}${nonarch_libdir}/sysusers.d/telemetry-demo.conf
}

FILES:${PN} += " \
    ${systemd_system_unitdir}/telemetry-demo.service \
    ${nonarch_libdir}/tmpfiles.d/telemetry-demo.conf \
    ${nonarch_libdir}/sysusers.d/telemetry-demo.conf \
    ${sysconfdir}/telemetry-demo/config.json \
"
