using UnityEngine;

public class ObjectThrow : MonoBehaviour
{
    [Header("生成するオブジェクト")]
    [SerializeField]
    GameObject placePrefab;

    [Header("投げる力")]
    [SerializeField]
    float throwPower = 10f;

    PlayerItem holder;

    void Start()
    {
        // 同じオブジェクトについている所持管理を取得
        holder = GetComponent<PlayerItem>();
    }

    void Update()
    {
        // 左クリックで投げる
        if (Input.GetKeyDown(KeyCode.E))
        {
            TryPlaceObject();
        }
    }

    void TryPlaceObject()
    {
        // 所持していなければ何もしない
        if (!holder.UseItem())
            return;

        // プレイヤーの前に生成
        Vector3 spawnPos = transform.position + transform.forward * 1.5f;

        GameObject obj = Instantiate(
            placePrefab,
            spawnPos,
            Quaternion.identity
        );

        // Rigidbodyを取得
        Rigidbody rb = obj.GetComponent<Rigidbody>();

        if (rb != null)
        {
            // プレイヤーの向いている方向へ投げる
            rb.AddForce(transform.forward * throwPower, ForceMode.Impulse);
        }
    }
}
