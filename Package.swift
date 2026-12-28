// swift-tools-version: 6.4
import PackageDescription

/// libsmb2 (LGPL 2.1 or later), only for listing the shares of an SMB server; see README.md.
///
/// The product is dynamic on purpose: the app stays closed source only while the user can replace the library.
let package = Package(
    name: "SMB2",
    platforms: [.macOS(.v26), .iOS(.v26), .tvOS(.v26)],
    products: [
        .library(name: "SMB2", type: .dynamic, targets: ["SMB2"])
    ],
    targets: [
        .target(
            name: "SMB2",
            sources: ["libsmb2/lib", "shim"],
            publicHeadersPath: "include",
            cSettings: [
                .headerSearchPath("shim"),
                .headerSearchPath("libsmb2/lib"),
                .headerSearchPath("libsmb2/include"),
                .headerSearchPath("libsmb2/include/smb2"),
                .headerSearchPath("libsmb2/include/apple"),
                .define("HAVE_CONFIG_H", to: "1"),
                .define("_U_", to: "__attribute__((unused))"),
                // libsmb2 reads one variable, NTLM_USER_FILE, whose file would replace the password the app gives.
                .define("getenv", to: "lumiere_smb2_no_environment"),
                // Warnings of the vendored source, which is not ours to change; for this target only.
                .disableWarning("shorten-64-to-32"),
                .disableWarning("deprecated-declarations"),
            ]
        )
    ]
)
