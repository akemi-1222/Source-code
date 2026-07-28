using UnityEngine;

public class PlayerAttack : MonoBehaviour
{
    //[SerializeField]
    //GameObject bulletPrefub; // 打ち出す球のオブジェクト
    //[SerializeField]
    //float attackPower = 10.0f; // 打ち出す速さ

    //[SerializeField]
    //GameObject camera; // 球の打ち出す方向をカメラを基にする
    //[SerializeField]
    //float attackHeight = 1.0f; // 地面からの高さ
    //[SerializeField]
    //float attackLength = 0.5f; //

    //// Start is called once before the first execution of Update after the MonoBehaviour is created
    //void Start()
    //{

    //}

    //// Update is called once per frame
    //void Update()
    //{
    //    // マウスが押されたか判定
    //    if (Input.GetMouseButtonDown(0))
    //    {
    //        // 球の発射位置の計算
    //        // いったん足元の位置を取得
    //        Vector3 pos = transform.position;
    //        // 発射位置を上に移動
    //        pos.y += attackHeight;
    //        // カメラの正面方向に押し出す
    //        pos += camera.transform.forward * attackLength;

    //        // 球を生成する（戻り値で生成した情報を返す）
    //        GameObject bullet = Instantiate(
    //                        bulletPrefub,
    //                        pos,
    //                        Quaternion.identity);


    //        // 生成されたbulletのRigidbodyを取得
    //        Rigidbody rb = bullet.GetComponent<Rigidbody>();

    //        // 球を飛ばす
    //        rb.AddForce(camera.transform.forward * attackPower,
    //                                        ForceMode.Impulse);


    //    }
    //}

    [SerializeField]
    GameObject bulletPrefab;   // 発射する球のPrefab

    [SerializeField]
    float attackPower = 10.0f; // 球を飛ばす強さ

    [SerializeField]
    float attackHeight = 1.2f; // 地面からの発射高さ

    [SerializeField]
    float attackDistance = 0.8f; // プレイヤー前方への距離

    // Updateは毎フレーム呼ばれる
    void Update()
    {
        // 左クリックで攻撃
        if (Input.GetMouseButtonDown(0))
        {
            Shoot();
        }
    }

    void Shoot()
    {
        //発射位置を計算
       
        // プレイヤーの位置を基準にする
        Vector3 spawnPos = transform.position;

        // 高さを調整（胸-顔あたり）
        spawnPos.y += attackHeight;

        // プレイヤーの正面方向に少し前へ
        spawnPos += transform.forward * attackDistance;

        // 球を生成
        // プレイヤーの向きに合わせて回転させる
        GameObject bullet = Instantiate(
            bulletPrefab,
            spawnPos,
            Quaternion.LookRotation(transform.forward)
        );

        // 球を飛ばす
        Rigidbody rb = bullet.GetComponent<Rigidbody>();

        // プレイヤーの正面方向へ力を加える
        rb.AddForce(transform.forward * attackPower, ForceMode.Impulse);
    }

}
